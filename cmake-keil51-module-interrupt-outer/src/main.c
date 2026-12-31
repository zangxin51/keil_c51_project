
#include <MCU/STC89C5xRC.H>
#include "Com/Com_Delay.h"
#include "Int/Int_Led.h"
#include "Dri/Dri_UART.h"
#include "Dri/Dri_INT0.h"
#include "Int/Int_Seven_Segment_Led.h"


void main(void)
{

    Int_Led_Init();
    Dri_INTO_Init();
    while (1)
    {

    }
}
