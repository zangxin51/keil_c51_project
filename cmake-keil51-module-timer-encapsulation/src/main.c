
#include <MCU/STC89C5xRC.H>
#include "Int/Int_Led.h"
#include "Dri/Dri_Timer0.h"

static u16 count = 0;

void toggleLED0(void) {
    if (count >= 499) {
        count = 0;
        P00 ^= 1; // 翻转电平
    }
    count++;
}

void main(void)
{

    Int_Led_Init();
    Dri_Timer0_RegisterCallback(toggleLED0);
    Dri_Timer0_Init();
    while (1)
    {

    }
}
