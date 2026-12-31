#include <MCU/STC89C5xRC.H>
#include <Com/Com_Delay.h>

/*
* 函数名称：UART_Init
 * 函数作用：初始化 UART 串口
 *
 * 配置目标：
 * 1. 串口模式1
 * 2. 8位数据位
 * 3. 无校验位
 * 4. 1位停止位
 * 5. 波特率 9600
 *
 * 晶振：11.0592MHz
 * Timer1：模式2，8位自动重装
 */
void Dri_UART_Init(void)
{
    // 配置串口模式1，允许接收
    SCON = 0x50;

    // 设置 SMOD = 0，UART 内部采用32分频
    PCON &= 0x7F;

    // 保留 Timer0 配置，清空 Timer1 配置
    TMOD &= 0x0F;

    // Timer1 工作在模式2：8位自动重装
    TMOD |= 0x20;

    // 设置 Timer1 自动重装值
    // 256 - 253 = 3
    // 定时器每3个计数时钟周期溢出一次
    TH1 = 0xFD;

    // 设置初始计数值
    TL1 = 0xFD;

    // 清除定时器1溢出标志（初始化状态）
    TF1 = 0;

    // 启动 Timer1
    TR1 = 1;

    // 初始化发送完成标志
    TI = 0;
}


/*
 * 函数名称：putchar
 * 函数作用：重定向标准字符输出到 UART
 *
 * printf() 输出字符时会调用该函数。
 */
char putchar(char c)
{
    // 将待发送字符写入串口缓冲寄存器
    // UART 硬件开始发送
    SBUF = c;

    // 等待 UART 完成当前字符的发送
    while (!TI);

    // 清除发送完成标志，准备下一次发送
    TI = 0;

    return c;
}

/*
 * 测试模板
 */
// void main(void)
// {
//     // 初始化 UART
//     UART_Init();
//
//     while (1)
//     {
//         // printf 输出字符串
//         // 每个字符最终通过 putchar() 发送
//         printf("Hello STC!\r\n");
//
//         // 延时
//         Delay(1000);
//     }
// }