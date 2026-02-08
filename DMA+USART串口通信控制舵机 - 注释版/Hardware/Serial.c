#include "stm32f10x.h"         
// 作用：引入STM32F1系列标准外设库头文件，包含USART、DMA、GPIO等外设的寄存器定义和API函数
// 原因：STM32标准库开发必须依赖该头文件，否则无法操作硬件外设

#include <string.h>
// 作用：引入字符串操作库，提供memset等字符串处理函数
// 原因：解析协议时需清空接收缓冲区，避免旧数据干扰，memset是常用清空函数


#include <stdio.h>												//在这里用不到
// 作用：引入C语言标准输入输出库，提供printf、fputc等函数支持
// 原因：后续需重定向fputc实现串口printf输出，用于调试信息打印
#include <stdarg.h>												//在这里用不到
// 作用：引入可变参数库，支持函数接收不确定数量的参数
// 原因：若需实现Serial_Printf等格式化输出函数，需依赖va_list、va_start等宏
#include "Delay.h"  
// 作用：引入自定义延时函数头文件，使用延时功能（本代码暂未直接调用，但保留兼容性）
// 原因：若后续需添加数据包等待逻辑，可直接使用Delay_ms函数，无需重复声明



#define DMA_RX_BUFFER_SIZE 6			//DMA 硬件接收数据的 “临时缓存”
// 作用：宏定义DMA接收缓冲区大小为6字节
// 原因：协议格式为"#数字d!"（如#123d!），6字节足够存储最长指令（含帧头、3位数字、帧尾、冗余字节），避免内存浪费
// 不能设置太大也不能太小，太大需要发送多次才能接收到，太小会导致有些数据发不完整，emmmm,应该有解决方法，要去学

uint8_t DMA_RxBuffer[DMA_RX_BUFFER_SIZE];
// 作用：声明8位无符号字符数组，作为DMA接收硬件缓冲区，存储串口原始字节流
// 原因：DMA只能搬运字节/半字/字类型，串口通信是字节流，uint8_t数组与数据类型匹配；缓冲区大小与宏定义一致，确保内存分配正确

uint8_t Serial_RxFlag;
// 作用：声明8位无符号变量，作为接收完成标志位（0=无指令，1=有完整指令）
// 原因：主函数通过轮询该标志判断是否处理指令，uint8_t占用内存小（1字节），满足二值逻辑需求
char Serial_RxPacket[10];				//软件解析后的数据 “最终存储区”
// 作用：声明字符数组，存储解析后的指令字符串（如"123"）
// 原因：指令中的数字是ASCII字符形式，需用字符数组存储；10字节足够存储9位数字+字符串结束符'\0'，避免溢出

/*
为什么不能只用一个数组？
如果只保留DMA_RxBuffer，去掉Serial_RxPacket：
DMA 是循环接收，当你还在解析DMA_RxBuffer里的#123d!时，新的串口数据会覆盖这个数组，导致解析到一半数据就变了（比如变成#456d!），最终得到错误的指令。
如果只保留Serial_RxPacket，让 DMA 直接存这里：
Serial_RxPacket是 10 字节，而你的协议是 6 字节 / 帧，会浪费 4 字节 SRAM；
解析后的数据需要长期保存，而 DMA 循环接收会覆盖它，后续逻辑无法使用。
*/



static uint8_t rx_index = 0; 
// 作用：声明静态8位无符号变量，作为DMA缓冲区软件读指针，记录当前解析到的位置
// 原因：DMA是循环接收，需指针跟踪读取进度；static修饰确保函数调用后指针状态不丢失，避免重复读取旧数据

void Serial_Init(void)
{
//1.开启外部时钟	
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_USART1, ENABLE);
	// 作用：开启USART1外设的时钟
    // 原因：STM32外设默认时钟关闭，必须先开启时钟才能配置寄存器；USART1挂载在APB2总线，需用对应时钟使能函数
	
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
	// 作用：开启GPIOA端口的时钟
    // 原因：USART1的TX引脚（PA9）和RX引脚（PA10）属于GPIOA端口，配置引脚前必须开启端口时钟，否则引脚无响应
	
    RCC_AHBPeriphClockCmd(RCC_AHBPeriph_DMA1, ENABLE);	
	// 作用：开启DMA1外设的时钟
    // 原因：DMA1挂载在AHB总线，需用对应时钟使能函数；DMA是独立外设，需单独开启时钟才能配置通道
//2.配置GPIO引脚（USART1收发引脚）
    GPIO_InitTypeDef GPIO_InitStructure;
	// 作用：声明GPIO初始化结构体变量，存储引脚配置参数
    // 原因：STM32标准库用结构体统一管理外设配置，GPIO需设置模式、引脚、速度等参数，结构体使配置更清晰

    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
	// 作用：设置GPIO模式为"复用推挽输出"
    // 原因：PA9是USART1_TX引脚，需输出串口发送信号；"复用"表示引脚功能交给USART1外设，"推挽输出"确保驱动能力强，通信稳定

    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_9;
	// 作用：指定配置的引脚为PA9
    // 原因：STM32F103C8T6的USART1_TX引脚固定为PA9，必须配置该引脚才能发送数据
	
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	// 作用：设置GPIO输出速度为50MHz
    // 原因：50MHz是中高速，满足9600波特率传输需求，速度过低可能导致信号失真，过高无必要
	
    GPIO_Init(GPIOA, &GPIO_InitStructure);
	// 作用：将配置参数应用到GPIOA端口，完成PA9引脚配置
    // 原因：结构体参数配置后，需通过该函数写入GPIO寄存器，硬件才会生效

    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;
	// 作用：修改GPIO模式为"上拉输入"
    // 原因：PA10是USART1_RX引脚，需接收串口信号；"上拉输入"使引脚默认拉高，避免无信号时浮空导致的干扰，确保接收稳定
	
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_10;
	// 作用：指定配置的引脚为PA10
    // 原因：STM32F103C8T6的USART1_RX引脚固定为PA10，必须配置该引脚才能接收数据
	
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	// 作用：设置GPIO输出速度为50MHz
    // 原因：50MHz是中高速，满足9600波特率传输需求，速度过低可能导致信号失真，过高无必要
	
    GPIO_Init(GPIOA, &GPIO_InitStructure);
	// 作用：将修改后的配置参数应用到GPIOA端口，完成PA10引脚配置
    // 原因：与PA9配置逻辑一致，确保串口收发引脚都正常工作
//3. 配置USART1串口参数
    USART_InitTypeDef USART_InitStructure;
	// 作用：声明USART初始化结构体变量，存储串口配置参数
    // 原因：串口配置参数多（波特率、数据位等），结构体统一管理，便于修改和维护
	
    USART_InitStructure.USART_BaudRate = 9600;
	// 作用：设置串口波特率为9600bps
    // 原因：9600波特率是串口常用速率，传输稳定、抗干扰强，适合短距离（如串口助手到单片机）通信

    USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
	// 作用：关闭硬件流控（RTS/CTS）
    // 原因：简单串口通信无需硬件流控，开启后需额外接线，增加复杂度，关闭更简洁

    USART_InitStructure.USART_Mode = USART_Mode_Tx | USART_Mode_Rx;	
    // 作用：设置串口为"收发双向模式"
    // 原因：项目需接收指令（RX）和发送调试信息（TX），因此同时开启收发模式
	
    USART_InitStructure.USART_Parity = USART_Parity_No;
	// 作用：关闭奇偶校验位
    // 原因：奇偶校验会增加额外字节，简单通信无需校验，关闭后传输效率更高，且串口助手默认无校验

    USART_InitStructure.USART_StopBits = USART_StopBits_1;
	// 作用：设置停止位为1位
    // 原因：1位停止位是串口默认配置，兼容性最好，适合大多数设备（如PC、串口助手）	
	
    USART_InitStructure.USART_WordLength = USART_WordLength_8b;
	// 作用：设置数据位为8位
    // 原因：8位数据位是最常用配置，能满足ASCII字符传输需求，与串口助手默认配置一致

    USART_Init(USART1, &USART_InitStructure);
	// 作用：将配置参数应用到USART1外设，完成串口配置
    // 原因：结构体参数配置后，需通过该函数写入USART寄存器，串口才能按设定参数工作
// 4. 配置DMA1通道5（USART1_RX专用通道）	
    DMA_InitTypeDef DMA_InitStructure;
	// 作用：声明DMA初始化结构体变量，存储DMA通道配置参数
    // 原因：DMA配置参数多（地址、数据宽度、模式等），结构体统一管理，便于修改和维护

    DMA_DeInit(DMA1_Channel5);				
	// 作用：复位DMA1通道5的配置，恢复默认值
    // 原因：防止该通道之前被其他功能使用（如项目复用代码），复位后配置更可靠，避免残留配置干扰	
	
    DMA_InitStructure.DMA_PeripheralBaseAddr = (uint32_t)&USART1->DR;
	// 作用：设置DMA外设基地址为USART1的数据寄存器（DR）地址
    // 原因：DMA接收的数据源是串口DR寄存器，数据从该寄存器搬运到内存缓冲区；(uint32_t)强制转换为32位地址，符合DMA外设地址要求
	
    DMA_InitStructure.DMA_PeripheralDataSize = DMA_PeripheralDataSize_Byte;
	// 作用：设置外设数据宽度为"字节"（8位）
    // 原因：串口DR寄存器每次接收1字节数据，数据宽度匹配才能正确搬运，避免数据错位
	
    DMA_InitStructure.DMA_PeripheralInc = DMA_PeripheralInc_Disable;
	// 作用：禁用外设地址自增
    // 原因：串口DR寄存器地址固定，每次接收数据都从该地址读取，无需自增；若启用自增，会读取错误寄存器地址
	
    DMA_InitStructure.DMA_MemoryBaseAddr = (uint32_t)DMA_RxBuffer;
	// 作用：设置DMA内存基地址为DMA_RxBuffer数组的首地址
    // 原因：DMA接收的数据需存储到内存缓冲区，该地址是数据目标地址；(uint32_t)强制转换为32位地址，符合DMA内存地址要求
	// 放在了SRAM
	
    DMA_InitStructure.DMA_MemoryDataSize = DMA_MemoryDataSize_Byte;
	// 作用：设置内存数据宽度为"字节"（8位）
    // 原因：DMA_RxBuffer是uint8_t数组（字节类型），数据宽度匹配才能正确存储，避免数据溢出
	
    DMA_InitStructure.DMA_MemoryInc = DMA_MemoryInc_Enable;
	// 作用：启用内存地址自增
    // 原因：每次接收1字节后，内存地址需自动+1，才能将下一字节存储到缓冲区下一个位置，实现连续接收
	
    DMA_InitStructure.DMA_BufferSize =DMA_RX_BUFFER_SIZE;		
	// 作用：设置DMA缓冲区大小为6字节（与DMA_RxBuffer大小一致）
    // 原因：缓冲区大小决定DMA一次能接收的最大字节数，必须与内存缓冲区大小一致，否则会导致内存溢出或接收不完整
	
    DMA_InitStructure.DMA_Mode = DMA_Mode_Circular;
	// 作用：设置DMA模式为"循环模式"
    // 原因：循环模式下，缓冲区满后自动从头覆盖，无需手动重置，适合持续接收串口指令（如连续发送多条指令）
	
    DMA_InitStructure.DMA_DIR = DMA_DIR_PeripheralSRC;
	// 作用：设置DMA传输方向为"外设到内存"（SRC=源端是外设）
    // 原因：DMA接收是从串口外设（DR寄存器）搬运数据到内存缓冲区，方向必须正确，否则数据会反向搬运（内存→外设），导致接收失败
	
    DMA_InitStructure.DMA_M2M = DMA_M2M_Disable;		
	// 作用：禁用"内存到内存"模式
    // 原因：当前是"外设到内存"的传输，不是内存之间的搬运，因此禁用该模式
	
    DMA_Init(DMA1_Channel5, &DMA_InitStructure);
	// 作用：将配置参数应用到DMA1通道5，完成DMA配置
    // 原因：DMA1通道5是USART1_RX的专用通道（STM32F1通道映射），必须配置该通道才能实现串口DMA接收
	
    DMA_Cmd(DMA1_Channel5, ENABLE);          
	// 作用：启用DMA1通道5
    // 原因：DMA初始化后默认关闭，需手动启用才能开始数据搬运
	
    USART_DMACmd(USART1, USART_DMAReq_Rx, ENABLE);
	// 作用：启用USART1的DMA接收请求
    // 原因：串口接收到数据后，需向DMA发送请求，触发DMA搬运数据；若不启用，DMA不会主动搬运，串口数据会堆积在DR寄存器
	
    USART_Cmd(USART1, ENABLE);               
	// 作用：启用USART1外设
    // 原因：串口初始化后默认关闭，启用后才能开始收发数据	
} 

// 函数总结：Serial_Init
// 核心功能：完成USART1串口、GPIO引脚、DMA1通道5的硬件配置，包括时钟开启、引脚模式设置、串口参数配置、DMA传输参数配置，最终使串口+DMA进入"持续接收数据"的工作状态
// 设计逻辑：遵循STM32外设初始化流程（时钟→引脚→外设参数→功能使能），确保硬件配置的正确性和兼容性，为后续数据接收和解析提供基础

void DMA_ParseProtocol(void)		//解析协议				
{
    uint8_t current_size = DMA_RX_BUFFER_SIZE - DMA_GetCurrDataCounter(DMA1_Channel5);
	// 作用：计算当前DMA缓冲区中已接收的有效数据长度
    // 原因：DMA_GetCurrDataCounter返回DMA剩余未接收字节数，缓冲区大小减去该值即为已接收数据长度，确保解析只处理已接收的有效数据

    uint8_t processed = 0;
	// 作用：声明8位无符号变量，作为已处理字节数计数器，记录当前解析了多少字节
    // 原因：遍历缓冲区时需跟踪解析进度，避免重复解析或遗漏数据
	
    static uint8_t frame_state = 0;		
	// 作用：声明静态8位无符号变量，作为协议解析状态机（0=等待帧头'#', 1=接收数字数据）
    // 原因：协议是"帧头+数据+帧尾"结构，状态机使解析逻辑清晰；static修饰确保函数调用后状态不丢失，支持跨调用的解析进度跟踪	
 
	static uint8_t data_cnt = 0;
	// 作用：声明静态8位无符号变量，作为数字字符计数器，记录当前接收了多少个数字
    // 原因：需限制数字字符个数（最多9个），避免Serial_RxPacket数组溢出；static修饰确保跨调用时计数器状态连续	
	// 这里限制 “最多 9 个数字字符”，是因为 Serial_RxPacket 数组的大小是 10
	// —— 这是合理的，没有出错，核心是避免数组溢出（你之前代码里定义的 char Serial_RxPacket[10]）
	
    while (processed < current_size)
    {
        uint8_t rx_data = DMA_RxBuffer[rx_index];
		// 作用：从DMA缓冲区中读取当前rx_index指向的字节数据，存入rx_data
        // 原因：按指针顺序读取数据，确保每个字节都被解析，不遗漏
		
        rx_index++;
		// 作用：软件读指针自增1，准备读取下一个字节
        // 原因：解析完当前字节后，指针需移动到下一个位置，避免重复解析同一个字节

        processed++;
		// 作用：已处理字节数计数器自增1，更新解析进度
        // 原因：与rx_index同步，确保processed准确反映已解析的字节数，避免循环无限执行
		
        if (rx_index >= DMA_RX_BUFFER_SIZE) 
		{
			rx_index = 0;
			// 作用：若指针超过缓冲区大小，重置为0，实现循环读取
            // 原因：DMA是循环模式，缓冲区满后会从头覆盖，指针也需循环，避免指针越界访问非法内存
		}	
        switch (frame_state)
        {
            case 0:// 等待帧头'#'
                if (rx_data == '#')
                {
                    frame_state = 1;
					// 作用：状态机切换到1（接收数字数据）
                    // 原因：检测到帧头'#'，说明后续是有效数据，进入对应解析状态

                    data_cnt = 0;
					// 作用：重置数字计数器为0
                    // 原因：新指令开始，计数器需从0开始统计数字个数，避免旧数据计数器干扰
					//？
                    memset(Serial_RxPacket, 0, sizeof(Serial_RxPacket));
					// 作用：清空指令缓冲区Serial_RxPacket（用0填充）
                    // 原因：避免上一条指令的残留字符与当前指令拼接，导致解析错误（如旧指令"123"残留，新指令"45"变成"453"）
					
                }
                break;// 跳出当前case，不执行其他状态逻辑

            case 1:// 接收数字数据
                if (rx_data >= '0' && rx_data <= '9')	// 判断当前字符是否为数字（ASCII码范围：'0'=0x30, '9'=0x39）
                {
                    if (data_cnt < 9)
					{
						Serial_RxPacket[data_cnt++] = rx_data;// 2. 存储数字字符
						// 作用：将数字字符存入Serial_RxPacket数组，计数器自增1
                        // 原因：数字字符是有效数据，需存储供后续转换
						// 为什么是9———Serial_RxPacket[10]
						// 这里的 data_cnt++ 是后置自增，
						// 实际逻辑是：先使用 data_cnt 当前的值作为数组下标，
					    // 存完数据后，data_cnt 再自增 1。
						//  a++（后置自增）：先使用变量 a 的当前值参与运算，运算结束后再将 a 的值加1。
						//  ++a（前置自增）：先将 a 的值加1，再使用加1后新值参与运算。
					}
                }
                else if (rx_data == 'd')					
                {
                    Serial_RxPacket[data_cnt] = '\0';
					// 作用：在Serial_RxPacket数组的当前数字字符后添加字符串结束符'\0'
                    // 原因：将存储的数字字符组合转为标准C字符串，确保atoi函数能正确识别字符串边界，避免读取随机内存数据
					
                    Serial_RxFlag = 1;
					// 作用：将接收完成标志位置1
                    // 原因：向主函数发送“指令解析完成”的同步信号，主函数通过轮询该标志判断是否处理指令

                    frame_state = 0; 
					// 作用：将协议解析状态机重置为初始状态0（等待帧头'#'）
                    // 原因：当前指令解析完成，准备接收下一条新指令，避免状态机停留在数据接收状态导致误解析

                    processed = current_size;
					// 作用：强制将已处理字节数计数器设为当前有效数据长度
                    // 原因：解析到完整指令后，无需继续处理缓冲区中剩余字节（可能是下一条指令的部分数据），直接退出循环提升效率

                    data_cnt = 0;	
					// 作用：将数字字符计数器重置为0
                    // 原因：与状态机同步复位，确保下一条指令的数字计数从0开始，避免残留计数导致数组溢出					
                }
                else if(rx_data == '!')	//为什么还要这个					
                {
                    frame_state = 0;
					// 作用：状态机重置为0（等待帧头）
                    // 原因：检测到非法字符'!'，当前指令无效，需重新等待合法帧头

                    data_cnt = 0;
					// 作用：数字计数器重置为0
                    // 原因：丢弃当前无效指令的计数，避免残留计数影响下一次解析
					
                    memset(Serial_RxPacket, 0, sizeof(Serial_RxPacket));
					// 作用：清空指令缓冲区Serial_RxPacket
                    // 原因：清除无效指令的残留字符，避免干扰下一次合法指令的解析
                }
                break;
            default:
				// 作用：处理状态机的异常状态（如frame_state被意外修改为非0/1值）
                // 原因：增强代码容错性，防止异常状态导致程序卡死
                frame_state = 0;
                data_cnt = 0;
                break;
        }
    }
}

// 函数总结：DMA_ParseProtocol
// 核心功能：基于状态机解析自定义串口协议“#数字d”，从DMA接收缓冲区中筛选帧头'#'、数字字符'0'-'9'
//			 和帧尾'd'，将有效数字字符组合为字符串存入Serial_RxPacket，解析完成后置位Serial_RxFlag
//			 ；检测到非法字符'!'时丢弃当前指令并复位状态机，支持连续指令的循环解析
// 设计逻辑：通过状态机实现“帧头识别-数据接收-帧尾确认”的标准化解析流程，搭配计数器和缓冲区清空机制，
//			 既保证了指令解析的准确性，又能有效过滤无效数据，同时通过提前退出循环优化执行效率

uint8_t Serial_GetRxFlag(void)
{
    if (Serial_RxFlag == 1)
    {
        Serial_RxFlag = 0;
        return 1;
    }
    return 0;
}


// 函数总结：Serial_GetRxFlag
// 核心功能：查询并清除接收完成标志位，向主函数反馈是否有完整解析的指令
// 设计逻辑：采用“查询+清除”的原子操作设计，既保证了主函数能准确获取指令状态，又避免了指令重复处理的问题，
// 			 是主函数与解析函数之间的关键同步接口
void Serial_ClearBuffer(void)
{
    memset(Serial_RxPacket, 0, sizeof(Serial_RxPacket));
    Serial_RxFlag = 0;
    rx_index = 0;  
}

// 函数总结：Serial_ClearBuffer
// 核心功能：清空指令缓冲区、复位接收完成标志位和DMA读指针，为下一次指令接收和解析做准备
// 设计逻辑：针对“旧数据残留”和“标志位误判”两个核心问题，通过缓冲区清空和状态复位实现解析环境的初始化，
//			 确保每次解析都是基于干净的数据和正确的状态，提升解析可靠性


//一.
//波特率选择：
//场景 1：短距离 + 稳定性优先（你的当前场景）
//需求：电脑串口助手→STM32（距离 < 1 米，比如杜邦线连接）、数据量小（6 字节 / 帧）；
//推荐波特率：9600（你当前用的，完全合适）；
//原因：传输稳定、抗干扰强，哪怕杜邦线接触不太好，也不容易丢数据，调试时几乎不会出乱码。
//场景 2：短距离 + 速度优先（比如需要频繁传数据）
//需求：STM32→传感器 / 模块（距离 < 0.5 米）、数据量稍大（比如每秒传 100 帧）；
//推荐波特率：115200；
//原因：速度是 9600 的 12 倍（115200 波特率≈11.5KB/s），短距离下稳定性依然很好，是 “速度 + 稳定” 的平衡点，也是 STM32 最常用的高速波特率。
//场景 3：中长距离 + 抗干扰（比如 20 米以上、工业环境）
//需求：STM32→远程设备（距离 10~50 米，比如 RS485 转串口）、强干扰环境（电机 / 继电器附近）；
//推荐波特率：2400/4800；
//原因：波特率越低，信号 “容错性” 越强，长距离或强干扰下不容易出错，工业现场常用 2400 波特率。
//场景 4：极短距离 + 极速传输（比如板载模块通信）
//需求：STM32→板载蓝牙 / WiFi 模块（距离 < 10cm，PCB 走线连接）；
//推荐波特率：57600/115200 / 甚至 1Mbps；
//原因：板载走线干扰极小，能支撑高速传输，比如 1Mbps 波特率≈100KB/s，适合传图片 / 大数据包。

//二.
//DMA_ParseProtocol：
//DMA：代表这个函数处理的是 “DMA 接收的串口数据”（数据存在 DMA 的接收缓冲区，比如你之前的DMA_RxBuffer）；
//Parse：是 “解析” 的意思，指把原始的字节流（比如#123d!）提取出有效信息（比如数字123）；
//Protocol：是 “协议” 的意思，对应你自定义的串口通信规则（比如#xd!的格式）。

//三.
//这个else if(rx_data == '!')不能删，它是协议解析的 “异常防护逻辑”—— 专门处理不完整 / 非法的!字符（比如单独收到!、或!出现在错误位置），避免状态机和缓冲区被脏数据污染。
//为什么必须保留？结合你的协议#xd!分析
//你的协议规则是：!是帧尾，必须出现在 “#开头、d之后” 的正确位置（比如#123d!的最后一位）。
//但实际串口通信中，可能出现异常情况：
//单独收到!（比如串口干扰，只发了一个!）；
//!出现在错误位置（比如#12!d3，!在中间）；
//协议不完整（比如只发了#123，突然中断，之后又发了!）。
//这个else if的作用，就是在!没有出现在 “合法帧尾位置” 时，强制重置解析状态：
//比如串口单独发来一个!，此时状态机可能还在 “等待帧头#”（frame_state=0），但收到了!—— 这属于非法数据，需要：
//把状态机重置为0（重新等合法帧头#）；
//清空计数器data_cnt和缓冲区Serial_RxPacket（避免脏数据残留）。
//如果你删掉它，会发生什么？
//假设串口发来一个单独的!：
//状态机不会被重置，可能停留在错误状态；
//Serial_RxPacket会残留之前的脏数据；
//下一次收到合法的#xd!时，解析逻辑会和残留的!混淆，导致指令错误。
//总结
//这个分支是 **“协议的安全网”**，处理 “!出现在非法位置” 的异常情况，确保解析逻辑的鲁棒性（抗干扰、防脏数据）—— 不仅不能删，反而要保留才能让你的串口协议更稳定。
//要不要我帮你梳理一份 “协议解析状态机的完整异常处理逻辑清单”，方便你后续扩展协议时参考？

//四.
//你这个理解其实不准确——DMA 接收数据也可以用中断（而且常用），只是和 “串口直接读取的中断”作用不同。核心区别是：中断的触发时机和目的，由 “数据谁来处理” 决定（DMA 处理 vs CPU 处理）。
//一、先明确两个场景的 “数据处理者”
//串口直接读取（无 DMA）：数据由CPU直接处理 —— 串口收到 1 字节，就触发中断，CPU 在中断里把数据从串口寄存器（USART->DR）读到内存；
//DMA 接收：数据由DMA 硬件自动搬运 —— 串口收到 1 字节，DMA 直接把数据从USART->DR搬到内存缓冲区，不需要 CPU 参与；但 DMA 完成搬运后，会触发DMA 中断，通知 CPU“数据已经搬完了，可以解析了”。
//二、为什么 “串口直接读取需要中断”？
//串口寄存器（USART->DR）只能存 1 字节数据，如果不用中断：
//CPU 无法实时知道 “串口有没有收到新数据”；
//若 CPU 没及时读走这 1 字节，下一个字节会覆盖它，导致数据丢失。
//所以必须用串口接收中断（USART_IT_RXNE）：串口收到 1 字节，就触发中断，CPU 立刻把数据读走，避免丢失。

//三、为什么 “DMA 接收时，不用串口中断，但可以用 DMA 中断”？
//1. 不用 “串口接收中断” 的原因：
//DMA 的核心是硬件自动搬运数据—— 串口收到 1 字节，DMA 会直接把USART->DR里的字节搬到内存缓冲区，不需要 CPU 插手。如果此时开了 “串口接收中断”，反而会让 CPU 频繁被打断（收 1 字节中断 1 次），失去 DMA “解放 CPU” 的意义。
//2. 可以用 “DMA 中断” 的原因：
//DMA 搬运完成后，需要通知 CPU“数据已经准备好，可以解析了”—— 这时候用DMA 传输完成中断（DMA_IT_TC），只在 “一帧数据搬完” 时触发 1 次中断，CPU 只需要在中断里处理解析逻辑，效率极高。
//四、你的代码问题：当前配置是 “串口中断 + DMA”，会冲突！
//看你的代码：你同时开了 ** 串口接收中断（USART_IT_RXNE）** 和 DMA 接收 —— 这会导致：
//串口收到 1 字节，既触发 “串口中断”，又触发 DMA 搬运；
//CPU 和 DMA 同时抢USART->DR里的数据，大概率会出现数据丢失、乱码。
//五、正确的配置逻辑
//场景						是否开串口中断（USART_IT_RXNE）	是否开 DMA 中断（DMA_IT_TC）	核心目的
//串口直接读取（无 DMA）	✅ 必须开						❌ 不用							实时读走串口寄存器的 1 字节数据
//DMA 接收					❌ 必须关						✅ 建议开						DMA 搬完数据后，通知 CPU 解析
//总结
//不是 “DMA 接收不能用中断”，而是不用 “串口中断”，但可以用 “DMA 中断”—— 二者的分工是：
//串口中断：CPU 自己收数据时，实时抢字节；
//DMA 中断：DMA 帮 CPU 收完数据后，通知 CPU 来处理。
//你的代码现在同时开了串口中断和 DMA，需要把USART_ITConfig(USART1, USART_IT_RXNE, ENABLE);改成DISABLE，避免冲突。
