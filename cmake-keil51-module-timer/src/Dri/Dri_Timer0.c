#include <MCU/STC89C5xRC.H>
#include <Com/Com_Types.h>

static u16 count;

void Dri_Timer0_Init(void) {
    EA = 1; /*开启总中断*/
    ET0 = 1; /*开启timer0中断*/
    // 优先级默认
    // 设置定时器模式：模式1，16位，TMOD不可以位寻址
    // GATE C/T# M1 M0
    // 0     0    0  1
    TMOD = 0x01;
    // 1ms  机器周期： 1/(11.0592M / 12)=1.0850694444444444e-06
    // 1ms需要的机器周期 0.001 / 1.0850694444444444e-06  = 921.6 = 922次
    // 65536 - 922 = 64614;
    // 64614%256 =102 64614/256 = 252
    TL0 = 102;
    TH0 = 252;
    TR0 = 1; /*启动定时器0*/
}

// Time0 ISP
void Dri_Timer0_ISP(void) interrupt 1 {
    TL0 = 102;
    TH0 = 252;
    count++;
    if (count >=500) { /*500ms 让led改变状态一次*/
        P00 = ~P00;
        count = 0;
    }
}