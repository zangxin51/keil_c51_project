/***
 * 矩阵键盘
           P24 P25 P26 P27
    // P20 +(0,0)---+---+---+ 1111 1110 fe
    // P21 +---+---+---+      1111 1101 fd
    // P22 +---+---+---+      1111 1011 fb
    // P23 +---+---+---+(3,3) 1111 0111 f7
 *
 */

#include <Com/Com_Types.h>
#include <Com/Com_Delay.h>
#include <MCU/STC89C5xRC.H>


#define KEY_PRESS 0
#define KEY_RELEASE 1


// 按行扫描
u8 Int_MatrixKeyButton_getKeyNum() {
    u8 keyNum = 0;
    u8 x, y_bit, y;
    u8 rows[4] = {0xfe, 0xfd, 0xfb, 0xf7};
    for (x = 0; x < 4; x++) {
        P2=rows[x];
        for (y = 0; y < 4; y++) {
            y_bit = 0x10 << y; //p24-p27 0001 0010 0100 1000
            if ((y_bit & P2) == 0) {
                Delay(10);
                while ((y_bit & P2) == 0);
                // Delay(10);
                if ((y_bit & P2) != 0) { // 按键释放
                    keyNum = 5 + x  * 4 + y;
                }
            }
        }
    }
    return keyNum;
}
