
#include <MCU/STC89C5xRC.H>
#include "Com/Com_Delay.h"
#include "Int/Int_Led.h"
#include "Dri/Dri_UART.h"
#include "Int/Int_Seven_Segment_Led.h"
#include "Int/Int_keyButton.h"
#include "Int/Int_MatrixKeyButton.h"

void main(void)
{
    u8 num;
    P34=0; /*关闭流水灯*/
    Int_Seg_Init();
    while (1)
    {
        /*同时显示1-20*/
        num = Int_keyButton_getKeyNum(); /*独立按键 1-4*/
        if (!num) {
            num = Int_MatrixKeyButton_getKeyNum();  /*矩阵键盘 5-20*/
        }
        if (num) { //只显示非0的数值
            Int_Seg_SaveIntegerNumToBuf(num); // 刷新周期不一致亮度显示不正确，后续可以使用定时器刷新
        }
        // 无论有没有按键，都持续刷新数码管
        Int_Seg_Refresh();
    }
}
