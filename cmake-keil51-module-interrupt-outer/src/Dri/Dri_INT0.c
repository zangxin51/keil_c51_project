// 外中断0

#include <MCU/STC89C5xRC.H>
#include <Com/Com_Types.h>
#include <Com/Com_Delay.h>

void Dri_INTO_Init(void) {
    // 开启总中断
    EA = 1;
    // 设置INT0 为下降沿触发
    IT0 = 1;
    // 开启INTO
    EX0 = 1;
    // 设置优先级 默认
}

void Dri_Int0_Handler(void) interrupt 0
 {
    // sw3 = p32/Int0
     // 消抖使用，按键按下后改变P00的led的状态
    if (P32 ==0) {
        Delay(1);
        if (P32 == 0) {
            while (P32 == 0);
            P00 = ~P00;
        }
    }
 }
