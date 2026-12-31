#ifndef CMAKE_KEIL51_MODULE_TIMER_DRI_TIMER0_H
#define CMAKE_KEIL51_MODULE_TIMER_DRI_TIMER0_H
#include "Com/Com_Types.h"
typedef void (*Callback)(void);

void Dri_Timer0_Init(void);
u8 Dri_Timer0_RegisterCallback(Callback callback);
u8 Dri_Timer0_RemoveCallback(Callback callback);
#endif //CMAKE_KEIL51_MODULE_TIMER_DRI_TIMER0_H