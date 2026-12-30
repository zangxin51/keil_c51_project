#include <MCU/STC89C5xRC.H>
#include <Com/Com_Delay.h>


#define LED_ENABLE P34 /*led enable*/
#define LED_ENABLE_ON 1
#define LED_ENABLE_OFF 0
#define LED_PIN P0

void Int_Led_Init() {
    LED_ENABLE = LED_ENABLE_ON;
}

void Int_Led_flashLed() {
    LED_PIN = 0x00;
    Delay(500);
    LED_PIN = 0xff;
    Delay(500);
}
