/***
* sw1-sw4 4个独立按键
 */
#include <Com/Com_Types.h>
#include <Com/Com_Delay.h>
#include <MCU/STC89C5xRC.H>

#define SW1 P42
#define SW2 P43
#define SW3 P32
#define SW4 P33

#define KEY_PRESS 0
#define KEY_RELEASE 1

u8 Int_keyButton_getKeyNum() {
    u8 keyNum = 0;
    if (SW1 == KEY_PRESS) {
        Delay(10);
        while (SW1 == KEY_PRESS);
        Delay(10);
        if (SW1 == KEY_RELEASE) {
            keyNum = 1;
        }
    }

    if (SW2 == KEY_PRESS) {
        Delay(10);
        while (SW2 == KEY_PRESS);
        Delay(10);
        if (SW2 == KEY_RELEASE) {
            keyNum = 2;
        }
    }

    if (SW3 == KEY_PRESS) {
        Delay(10);
        while (SW3 == KEY_PRESS);
        Delay(10);
        if (SW3 == KEY_RELEASE) {
            keyNum = 3;
        }
    }

    if (SW4 == KEY_PRESS) {
        Delay(10);
        while (SW4 == KEY_PRESS);
        Delay(10);
        if (SW4 == KEY_RELEASE) {
            keyNum = 4;
        }
    }
    return keyNum;
}
