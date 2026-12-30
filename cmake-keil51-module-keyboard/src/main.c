
#include <MCU/STC89C5xRC.H>
#include "Com/Com_Delay.h"
#include "Int/Int_Led.h"
#include "Dri/Dri_UART.h"
#include "Int/Int_Seven_Segment_Led.h"
#include "Int/Int_keyButton.h"
#include "Int/Int_MatrixKeyButton.h"

// void main(void)
// {
//     u8 num;
//     P34=0; /*关闭流水灯*/
//     Int_Seg_Init();
//     Int_Seg_SaveIntegerNumToBuf(15);
//     while (1)
//     {
//         // num = Int_keyButton_getKeyNum();
//         // if (!num) {
//             // num = Int_MatrixKeyButton_getKeyNum();
//         // }
//         // if (num) { //只显示非0的数值
//             // Int_Seg_SaveIntegerNumToBuf(num); // 刷新周期不一致亮度显示不正确，后续可以使用定时器刷新
//         // }
//         // 无论有没有按键，都持续刷新数码管
//         Int_Seg_Refresh();
//     }
// }

void main(void)
{
    P34=0;
    P36 = 0;

    while (1)
    {
        // 第一位显示1
        P1 &= 0xC7;
        P1 |= (6 << 3);
        P0 = 0x06;
        Delay(5);

        // 第二位显示5
        P1 &= 0xC7;
        P1 |= (7 << 3);
        P0 = 0x6D;
        Delay(5);
    }
}
