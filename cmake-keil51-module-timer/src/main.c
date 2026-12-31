
#include <MCU/STC89C5xRC.H>
#include "Com/Com_Delay.h"
#include "Int/Int_Led.h"
#include "Dri/Dri_UART.h"
#include "Int/Int_Seven_Segment_Led.h"


void main(void)
{
    Int_Seg_SaveFloatNumToBuf(555.55f);
    while (1)
    {
        Int_Seg_Refresh();
    }
}
