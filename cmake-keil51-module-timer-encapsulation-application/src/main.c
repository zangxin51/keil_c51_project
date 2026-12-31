#include <MCU/STC89C5xRC.H>
#include "Int/Int_Led.h"
#include "Dri/Dri_Timer0.h"
#include "Int/Int_Seven_Segment_Led.h"
#include "Int/Int_keyButton.h"

/***
 *需求：sw1控制led流水灯，流水灯延时为200ms
 * sw2控制数码管显示数字任意：12345678
 * 数码管和流水灯同时只显示一种
 *
 */

void main(void) {
    u8 keyNum;
    Int_Led_Init();
    Dri_Timer0_Init();
    Int_Seg_SaveIntegerNumToBuf(12345678);
    while (1) {
        keyNum = Int_keyButton_getKeyNum();
        if (keyNum) {
            switch (keyNum) {
                case 1: /*sw1*/
                    // 开启流水灯
                    P34=1;
                    P36=1;
                    Dri_Timer0_RegisterCallback(Int_Led_FlowLedByTimer);
                    Dri_Timer0_RemoveCallback(Int_Seg_RefreshByTimer);
                    break;
                case 2: /*sw2*/
                    // 开启数码管
                    P34=0;
                    P36=0;
                    Dri_Timer0_RegisterCallback(Int_Seg_RefreshByTimer);
                    Dri_Timer0_RemoveCallback(Int_Led_FlowLedByTimer);
                    break;
            }
        }
    }
}
