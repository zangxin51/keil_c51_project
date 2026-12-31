#include <stdio.h>
#include <MCU/STC89C5xRC.H>
#include <Com/Com_Delay.h>
#include <Com/Com_Types.h>
#include <string.h>

// 0的字模就是0x3f
// 数字0-9的字模分别对应到数组索引的0-9后续使用
static code u8 segments_code[10] = {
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
 * 显示对应位置的数码管,从显存取数据，显存
 *
 * @param pos 位置 0-7
 */
static void seg_showSegmentLedByCode(const u8 pos);
// 数码管显示缓存，显存，第二版，显存直接放字模，而不是字模的索引，便于操作小数点
static u8 segments_buffer[8];
// 显存思路：1.把要显示的数字先写入缓存
// 2.然后调用refresh来来遍历显存数组，实现动态数码管

/**
 * 放入缓存，并不立即显示，
 * 显示需要调用 @link Int_Seg_Refresh 方法
 * @param num 要让数码管显示的整数 范围0-999_999_99
 */
void Int_Seg_SaveIntegerNumToBuf(u32 num) {
    int i=7;
    while (num!=0) {
        segments_buffer[i] = segments_code[num%10];
        num /=10;
        i--;
    }
}
// 浮点数比较麻烦放在最后面处理

/**
 * 刷新数码管显存到数码管显示
 */
void Int_Seg_Refresh() {
    u8 i;
    for (i=0;i<8;i++) {
        seg_showSegmentLedByCode(i);
        DelayUs(30);
    }
}

void Int_Seg_RefreshByTimer(void) {
    static u8 i;
    seg_showSegmentLedByCode(i++%8);
}

/**
 * 显示对应位置的数码管,从显存取数据，显存
 *
 * @param pos 位置 0-7
 */
static void seg_showSegmentLedByCode(const u8 pos) {
    // 关闭使能
    P36=0x01;
    // 位选 p13 14 15
    // 1100 0111
    P1 &= 0xc7; // 先清理位选
    P1 |= pos << 3; // 然后选择当前位置
    // 段选
    P0 = segments_buffer[pos];
    // 使能
    P36=0x00;
}



// 第一版 加上static封装成private，避免后续使用
static void Int_Seg_Init(void) {
    // 暂时没有想到要初始化的东西
}

void Int_Seg_SaveFloatNumToBuf(float val) {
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
        Int_Seg_SaveIntegerNumToBuf((u32) val);
        return;
    }

    last = &buf[len - 1];
    idx = 7;

    // 小数点右侧
    while (last > p && idx >= 0)
    {
        segments_buffer[idx] = segments_code[*last - '0'];
        idx--;
        last--;
    }

    // 跳过小数点
    last--;

    // 小数点左侧最后一位
    if (idx >= 0)
    {
        segments_buffer[idx] = segments_code[*last - '0'] | 0x80; //增加小数点
        idx--;
        last--;
    }

    // 小数点左侧剩余数字
    while (last >= buf && idx >= 0)
    {
        segments_buffer[idx] = segments_code[*last - '0'];
        idx--;
        last--;
    }
}


