#include <MCU/STC89C5xRC.H>
#include <Com/Com_Types.h>
#define MAX_CALLBACK_COUNT 4
typedef void (*Callback)(void);

Callback callbackList[MAX_CALLBACK_COUNT];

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

/**
 * 将回调函数注册到定时器的中断处理任务中, 每1ms轮询一次
 *
 * @param callback 注册的函数
 * @return 1=注册成功 0=注册失败
 */
u8 Dri_Timer0_RegisterCallback(Callback callback) {
    int i;
    // 查看是否时已经注册了，如果已经注册了，就不再再次注册
    for (i=0;i<MAX_CALLBACK_COUNT;i++) {
        if (callbackList[i] == callback)
            return 1;
    }
    // 注册
    for (i=0;i<MAX_CALLBACK_COUNT;i++) {
        if (callbackList[i] == NULL) {
            callbackList[i] = callback;
            return 1;
        }
    }
    return 0;
}

/**
 * 删除注册到Timer0的回调函数
 *
 * @param callback 要删除的回调函数
 * @return 1=删除成功 0=删除失败
 */
u8 Dri_Timer0_RemoveCallback(Callback callback) {
    int i;
    for (i=0;i<MAX_CALLBACK_COUNT;i++) {
        if (callback == callbackList[i]) {
            callbackList[i] = NULL;
            return 1;
        }
    }
    return 0;
}

/**
 * 在Timer0的中断处理过程中，轮询注册的回调函数，并执行回调任务
 */
void Dri_Timer0_processTask(void) interrupt 1 {
    int i;
    TL0 = 102;
    TH0 = 252;
    for (i=0;i<MAX_CALLBACK_COUNT;i++) {
        if (callbackList[i] != NULL) {
            callbackList[i]();
        }
    }
}