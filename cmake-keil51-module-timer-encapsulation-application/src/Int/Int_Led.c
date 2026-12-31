#include <MCU/STC89C5xRC.H>
#include <Com/Com_Delay.h>

#include "Com/Com_Types.h"


#define LED_ENABLE P34 /*led enable*/
#define LED_ENABLE_ON 1
#define LED_ENABLE_OFF 0
#define LED_PIN P0

static u16 count = 200;

// 共阳极流水灯
static code u8 led_flow[14] = {
    ~0x01,
    ~0x02,
    ~0x04,
    ~0x08,
    ~0x10,
    ~0x20,
    ~0x40,
    ~0x80,
    ~0x40,
    ~0x20,
    ~0x10,
    ~0x08,
    ~0x04,
    ~0x02
};

void Int_Led_Init() {
    LED_ENABLE = LED_ENABLE_ON;
}

void Int_Led_flashLed() {
    LED_PIN = 0x00;
    Delay(500);
    LED_PIN = 0xff;
    Delay(500);
}

void Int_Led_FlowLedByTimer(void) {
    if (count  % 200 == 0) {
        P0=led_flow[count/200 -1];
        if (count == 2800) {
            count = 0;
        }
    }
    count++;
}
