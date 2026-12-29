#include <STC89C5xRC.H>
#include <stdio.h>
#include <string.h>

#include "delay.h"
#include "uart.h"


typedef unsigned char u8;

// 0的字模就是0x3f
// 数字0-9的字模分别对应到数组索引的0-9后续使用
u8 segments_code[10] = {
    0x3F,   // 0: A B C D E F
    0x06,   // 1: B C
    0x5B,   // 2: A B D E G
    0x4F,   // 3: A B C D G
    0x66,   // 4: B C F G
    0x6D,   // 5: A C D F G
    0x7D,   // 6: A C D E F G
    0x07,   // 7: A B C
    0x7F,   // 8: A B C D E F G
    0x6F    // 9: A B C D F G
};

/**
 * 显示对应位置的数码管
 *
 * @param pos 位置
 * @param num 数值
 */
void seg_showSegmentLed(const u8 pos, const u8 num, const u8 isShowDp) {
    // 关闭使能
    P36=0x01;
    // 位选 p13 14 15
    // 1100 0111
    P1 &= 0xc7; // 先清理位选
    P1 |= pos << 3; // 然后选择当前位置
    // 段选
    if (isShowDp) {
        P0 = segments_code[num%10] | 0x80;
    } else {
        P0 = segments_code[num%10];
    }

    // 使能
    P36=0x00;
}

/**
 * 显示整数，范围是0-99999999
 * @param num 要显示的整数
 */
void seg_showIntNum(unsigned long num) {
    short count =7;
    while (num !=0 && count >=0) {
        seg_showSegmentLed(count,num%10,0);
        num /=10;
        count--;
        Delay(1);
    }
}

/**
 * 显示浮点数
 * 思路：浮点数转为字符串，查找小数点，分别处理小数点，小数点右面，左面
 * 注意：数码管排列为第0-7，高位（右边）放小数，保持右对齐的
 */
void seg_showFloatNum(float val)
{
    char buf[20];
    u8 len;
    signed char idx;
    char *p;
    char *last;

    sprintf(buf, "%.2f", val);

    len = strlen(buf);
    p = strchr(buf, '.');

    // // 使用 "%.2f" 格式化浮点数，固定保留两位小数，因此正常情况下字符串一定包含小数点。
    // 这个条件是进入不了的
    if (p == NULL)
    {
        seg_showIntNum((unsigned long)val);
        return;
    }

    last = &buf[len - 1];
    idx = 7;

    // 小数点右侧
    while (last > p && idx >= 0)
    {
        seg_showSegmentLed(idx, *last - '0', 0);
        idx--;
        last--;
        Delay(1);
    }

    // 跳过小数点
    last--;

    // 小数点左侧最后一位
    if (idx >= 0)
    {
        seg_showSegmentLed(idx, *last - '0', 1);
        idx--;
        last--;
        Delay(1);
    }

    // 小数点左侧剩余数字
    while (last >= buf && idx >= 0)
    {
        seg_showSegmentLed(idx, *last - '0', 0);
        idx--;
        last--;
        Delay(1);
    }
}

void main(void)
{
    // int i;
    UART_Init();
    P34=0x00; // 关闭led，避免复用端口干扰
    // 数码管使能
    P36=0x00;
    // 数码管是共阴极接法
    // 位选 p13 14 15对应38decoder的的a0 a1 a2
    // 段选 A B C D E F G DP 对应 p00 -- p07
    //   A
    // F   B
    //   G
    // E   C
    //   D   DP
    // 第一位
    P13=1;
    P14=0;
    P15=0;
    // 显示数字0
    P00 = 1;
    P01 = 1;
    P02 = 1;
    P03 = 1;
    P04 = 1;
    P05 = 1;
    P06 = 0;
    P07 = 0;

    while (1)
    {
        seg_showFloatNum(5555.23f);
        // seg_showFloatNum(3333);
        // seg_showIntNum(12349999);
        // for (i=0;i<8;i++) {
        //     seg_showSegmentLed(i,i+1);
        //     Delay(1);
        // }
    }
}

void testFlowLed(void) {
    P34 = 0x01; //led使能
    // 共阳极接法
    P0 = ~0x01;
    Delay(500);

    P0 = ~0x02;
    Delay(500);

    P0 = ~0x04;
    Delay(500);

    P0 = ~0x08;
    Delay(500);

    P0 = ~0x10;
    Delay(500);

    P0 = ~0x20;
    Delay(500);

    P0 = ~0x40;
    Delay(500);

    P0 = ~0x80;
    Delay(500);

    P0 = ~0x40;
    Delay(500);

    P0 = ~0x20;
    Delay(500);

    P0 = ~0x10;
    Delay(500);

    P0 = ~0x08;
    Delay(500);

    P0 = ~0x04;
    Delay(500);

    P0 = ~0x02;
    Delay(500);
}
