
#include <STC89C5xRC.H>

void Delay(unsigned int ms)
{
    unsigned int i, j;

    for (i = 0; i < ms; i++)
    {
        for (j = 0; j < 120; j++);
    }
}

void UART_Init(void)
{
    SCON = 0x50;  // 8位数据，可变波特率

    TMOD &= 0x0F;
    TMOD |= 0x20; // 定时器1，8位自动重装

    TH1 = 0xFD;   // 11.0592MHz，9600波特率
    TL1 = 0xFD;

    TR1 = 1;
    TI = 1;
}

char putchar(char c)
{
    SBUF = c;

    while (!TI);

    TI = 0;

    return c;
}

void main(void)
{
    UART_Init();

    while (1)
    {
        printf("Hello STC!\r\n");
        Delay(1000);
    }
}
