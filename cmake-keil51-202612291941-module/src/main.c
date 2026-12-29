
#include <MCU/STC89C5xRC.H>
#include "Com/Com_Delay.h"
#include "Int/Int_Led.h"
#include "Dri/Dri_UART.h"


void main(void)
{

    Int_Led_Init();
    Dri_UART_Init();
    while (1)
    {
       Int_Led_flashLed();
        printf("hello world");
    }
}
