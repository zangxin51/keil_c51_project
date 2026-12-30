
#include <MCU/STC89C5xRC.H>
#include "Com/Com_Delay.h"
#include "Int/Int_Led.h"
#include "Dri/Dri_UART.h"
#include "Int/Int_Seven_Segment_Led.h"


void main(void)
{

    // Int_Led_Init(); // P0引脚复用到led和数码管，有干扰，不能同时使用
    // Dri_UART_Init(); // 串口调试使用
    // Int_Seg_SaveIntegerNumToBuf(12345678);
    Int_Seg_SaveFloatNumToBuf(123456.7f);
    while (1)
    {
        // Int_Led_flashLed(); // led闪烁
        // printf("hello world"); //串口调试使用

        Int_Seg_Refresh();
    }
}
