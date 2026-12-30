#include <intrins.h>

void Delay1us(void)	//@11.0592MHz
{
    _nop_();
    _nop_();
    _nop_();
}


void Delay1ms(void)	//@11.0592MHz
{
    unsigned char data i, j;

    _nop_();
    _nop_();
    _nop_();
    i = 11;
    j = 190;
    do
    {
        while (--j);
    } while (--i);
}

void Delay(unsigned int ms)
{
    for (;ms >0;ms--)
        Delay1ms();
}

void DelayUs(unsigned int us)
{
    for (;us >0;us--)
        Delay1us();
}

