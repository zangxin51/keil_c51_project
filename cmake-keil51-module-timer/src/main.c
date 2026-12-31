
#include <MCU/STC89C5xRC.H>
#include "Int/Int_Led.h"
#include "Dri/Dri_Timer0.h"

void main(void)
{

    Int_Led_Init();
    Dri_Timer0_Init();
    while (1)
    {

    }
}
