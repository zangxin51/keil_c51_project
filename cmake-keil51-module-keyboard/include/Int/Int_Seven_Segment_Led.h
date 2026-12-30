#ifndef CMAKE_KEIL51_202612291941_MODULE_INT_SEVEN_SEGMENT_LED_H
#define CMAKE_KEIL51_202612291941_MODULE_INT_SEVEN_SEGMENT_LED_H
#include <Com/Com_Types.h>

void Int_Seg_SaveIntegerNumToBuf(u32 num);
void Int_Seg_SaveFloatNumToBuf(float val);
void Int_Seg_Refresh();
void Int_Seg_Init(void);
void seg_showSegmentLedByCode(const u8 pos);

#endif //CMAKE_KEIL51_202612291941_MODULE_INT_SEVEN_SEGMENT_LED_H