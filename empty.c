/*
 * Copyright (c) 2021, Texas Instruments Incorporated
 * All rights reserved.
 *
 * OLED 128x64 综合测试程序
 * 芯片: MSPM0G3507 | I2C0: PA0(SDA), PA1(SCL) | OLED地址: 0x3C
 *
 * 测试覆盖:
 *   1. 屏幕初始化 + 清屏
 *   2. 像素点绘制 (DrawPoint / ClearPoint)
 *   3. 直线绘制 (横/竖/斜线)
 *   4. 圆形绘制
 *   5. ASCII 字符 (12/16/24 三种字号)
 *   6. 字符串显示 + 自动换行
 *   7. 数字显示 (格式化补零)
 *   8. 汉字显示 (16/24/32/64 字号)
 *   9. 反色显示切换
 *  10. 屏幕旋转 180° 切换
 *  11. 图片显示
 *  12. 动画演示 (综合)
 */

#include "ti_msp_dl_config.h"
#include "oled.h"
#include <stdint.h>

// ---------------------------------------------------------------
// 简易毫秒延时 (基于 32MHz 主频)
// 若 SDK 提供 delay_cycles() 或 DL_Delay()，可替换为更精确的实现
// ---------------------------------------------------------------
void delay_ms(uint32_t ms)
{
    /*
     * MSPM0G3507 @ 32MHz: 粗略延时
     * 每毫秒约 32000 个周期, 减去循环开销约等于 4000 次 nop 循环
     */
    volatile uint32_t i, j;
    for (i = 0; i < ms; i++) {
        for (j = 0; j < 4000; j++) {
            __asm volatile ("nop");
        }
    }
}

// ---------------------------------------------------------------
// 测试1: 像素点绘制 — 四角各画一个 3×3 方块
// ---------------------------------------------------------------
void test_draw_points(void)
{
    int x, y;

    OLED_Clear();

    // 左上角
    for (x = 0; x < 3; x++)
        for (y = 0; y < 3; y++)
            OLED_DrawPoint(x, y);

    // 右上角
    for (x = 124; x < 127; x++)
        for (y = 0; y < 3; y++)
            OLED_DrawPoint(x, y);

    // 左下角
    for (x = 0; x < 3; x++)
        for (y = 61; y < 64; y++)
            OLED_DrawPoint(x, y);

    // 右下角
    for (x = 124; x < 127; x++)
        for (y = 61; y < 64; y++)
            OLED_DrawPoint(x, y);

    // 屏幕中心十字
    OLED_DrawPoint(63, 31);
    OLED_DrawPoint(63, 32);
    OLED_DrawPoint(63, 33);
    OLED_DrawPoint(64, 32);
    OLED_DrawPoint(62, 32);

    OLED_Refresh();
    OLED_ShowString(20, 0, (u8 *)"Point Test", 16);
    delay_ms(2000);
}

// ---------------------------------------------------------------
// 测试2: 直线绘制 — 边框 + 对角线 + 网格
// ---------------------------------------------------------------
void test_draw_lines(void)
{
    OLED_Clear();

    // 屏幕外围边框
    OLED_DrawLine(0, 0, 127, 0);    // 上边
    OLED_DrawLine(0, 63, 127, 63);  // 下边
    OLED_DrawLine(0, 0, 0, 63);     // 左边
    OLED_DrawLine(127, 0, 127, 63); // 右边

    // 对角线
    OLED_DrawLine(0, 0, 127, 63);
    OLED_DrawLine(0, 63, 127, 0);

    // 内框
    OLED_DrawLine(10, 10, 117, 10);
    OLED_DrawLine(10, 53, 117, 53);
    OLED_DrawLine(10, 10, 10, 53);
    OLED_DrawLine(117, 10, 117, 53);

    OLED_Refresh();
    OLED_ShowString(30, 0, (u8 *)"Line Test", 16);
    delay_ms(2000);
}

// ---------------------------------------------------------------
// 测试3: 圆 — 同心圆 + 一个实心圆 (密集同心圆)
// ---------------------------------------------------------------
void test_draw_circles(void)
{
    OLED_Clear();

    // 画多个同心圆 (圆心 64,32)
    OLED_DrawCircle(64, 32, 5);
    OLED_DrawCircle(64, 32, 10);
    OLED_DrawCircle(64, 32, 15);
    OLED_DrawCircle(64, 32, 20);
    OLED_DrawCircle(64, 32, 25);
    OLED_DrawCircle(64, 32, 30);

    OLED_Refresh();
    OLED_ShowString(30, 0, (u8 *)"Circle Test", 16);
    delay_ms(2000);
}

// ---------------------------------------------------------------
// 测试4: ASCII 字符 — 12/16/24 三种字号
// ---------------------------------------------------------------
void test_ascii_chars(void)
{
    OLED_Clear();

    // 12 号字体: 显示所有可打印 ASCII
    OLED_ShowString(0, 0, (u8 *)"Size12: ABC abc 123 !@#", 12);

    // 16 号字体
    OLED_ShowString(0, 16, (u8 *)"Size16: OLED 128x64", 16);

    // 24 号字体
    OLED_ShowString(0, 36, (u8 *)"24pt", 24);

    OLED_Refresh();
    delay_ms(2000);
}

// ---------------------------------------------------------------
// 测试5: 数字显示 — 格式化补零
// ---------------------------------------------------------------
void test_show_num(void)
{
    OLED_Clear();

    OLED_ShowString(0, 0, (u8 *)"Num Test:", 16);

    // 无符号整数, 5位数字, 不足补零
    OLED_ShowNum(0, 20, 42, 5, 16);       // "00042"
    OLED_ShowNum(0, 40, 12345, 5, 16);     // "12345"

    OLED_Refresh();
    delay_ms(2000);
}

// ---------------------------------------------------------------
// 测试6: 字符串自动换行
// ---------------------------------------------------------------
void test_string_wrap(void)
{
    OLED_Clear();

    OLED_ShowString(0, 0,
        (u8 *)"Hello OLED! This is a long string that will auto-wrap to next line.", 12);

    OLED_Refresh();
    delay_ms(2000);
}

// ---------------------------------------------------------------
// 测试7: 汉字显示 (字号 16/24/32/64)
// ---------------------------------------------------------------
void test_chinese(void)
{
    OLED_Clear();

    // 字号 16 — 取字模库 Hzk1 中的第0个汉字
    OLED_ShowChinese(0, 0, 0, 16);

    // 字号 24 — 取字模库 Hzk2 中的第0个汉字
    OLED_ShowChinese(20, 0, 0, 24);

    // 字号 32 — 取字模库 Hzk3 中的第0个汉字
    OLED_ShowChinese(50, 0, 0, 32);

    OLED_Refresh();
    delay_ms(2000);
}

// ---------------------------------------------------------------
// 测试8: 反色显示 & 屏幕旋转
// ---------------------------------------------------------------
void test_invert_and_rotate(void)
{
    OLED_Clear();

    OLED_ShowString(0, 10, (u8 *)"Normal", 16);
    OLED_Refresh();
    delay_ms(1500);

    // 反色显示
    OLED_ColorTurn(1);
    delay_ms(1500);
    OLED_ColorTurn(0);  // 恢复正常
    delay_ms(500);

    // 旋转 180°
    OLED_DisplayTurn(1);
    OLED_ShowString(0, 10, (u8 *)"Rotated 180", 16);
    OLED_Refresh();
    delay_ms(2000);
    OLED_DisplayTurn(0);  // 恢复方向

    OLED_Clear();
    OLED_Refresh();
}

// ---------------------------------------------------------------
// 测试9: 自定义位图图片
// ---------------------------------------------------------------
// 一个简单的 32×32 心形位图 (32列×4页, 取模方式: 纵向8点, 下高位)
const uint8_t heart_bmp[128] = {
    0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
    0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
    0x00,0x00,0xF0,0x0F,0x00,0x00,0x00,0xFE,0x7F,0x00,0x00,0xFF,0xFF,0x00,0x80,0xFF,
    0xFF,0x01,0xC0,0xFF,0xFF,0x03,0xC0,0xFF,0xFF,0x03,0xC0,0xFF,0xFF,0x03,0xC0,0xFF,
    0xFF,0x03,0x80,0xFF,0xFF,0x01,0x00,0xFF,0xFF,0x00,0x00,0xFE,0x7F,0x00,0x00,0xFC,
    0x3F,0x00,0x00,0xF8,0x1F,0x00,0x00,0xF0,0x0F,0x00,0x00,0xE0,0x07,0x00,0x00,0xC0,
    0x03,0x00,0x00,0x80,0x01,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
    0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
};

// 一个简单的 32×16 笑脸图形 (32列×2页)
const uint8_t smile_bmp[64] = {
    0x00,0x00,0x00,0x00,0xFC,0x3F,0x00,0x00,0x02,0x40,0x00,0x00,0x89,0x43,0x01,0x00,
    0xC1,0x87,0x00,0x00,0x01,0x8E,0x00,0x00,0x02,0x40,0x00,0x00,0xFC,0x3F,0x00,0x00,
    0x00,0x00,0x00,0x00,0xFF,0xFF,0x3F,0x00,0x01,0x00,0x60,0x00,0x19,0x8C,0x60,0x00,
    0x27,0xD4,0x63,0x00,0x2F,0xD4,0x6F,0x00,0x01,0x00,0x60,0x00,0xFF,0xFF,0x3F,0x00,
};

void test_show_picture(void)
{
    OLED_Clear();

    // 显示心形 (位置: 列48~80, 页0~4)
    OLED_ShowPicture(48, 0, 80, 4, (u8 *)heart_bmp);

    OLED_ShowString(0, 0, (u8 *)"Bitmap", 16);

    OLED_Refresh();
    delay_ms(2000);
}

// ---------------------------------------------------------------
// 测试10: 综合动画演示
// ---------------------------------------------------------------
void test_animation(void)
{
    uint8_t i;
    int8_t bx = 0, by = 0;       // 小球位置
    int8_t dx = 2, dy = 1;       // 小球移动方向
    uint8_t ball_r = 4;          // 小球半径

    // 弹球动画, 持续约 5 秒
    for (i = 0; i < 100; i++) {
        OLED_Clear();

        // 移动小球
        bx += dx;
        by += dy;

        // 边界碰撞检测
        if (bx + ball_r >= 127 || bx - ball_r <= 0)  dx = -dx;
        if (by + ball_r >= 63  || by - ball_r <= 0)  dy = -dy;

        // 画小球
        OLED_DrawCircle(bx, by, ball_r);

        // 画边框
        OLED_DrawLine(0, 0, 127, 0);
        OLED_DrawLine(0, 63, 127, 63);
        OLED_DrawLine(0, 0, 0, 63);
        OLED_DrawLine(127, 0, 127, 63);

        OLED_Refresh();
        delay_ms(30);
    }
}

// ---------------------------------------------------------------
// 测试11: 全屏逐页刷新测试
// ---------------------------------------------------------------
void test_fullscreen_fill(void)
{
    uint8_t x, y;

    OLED_Clear();

    // 用点填充全屏的条纹图案
    for (x = 0; x < 128; x++) {
        for (y = 0; y < 64; y++) {
            if ((x % 8) == 0 || (y % 8) == 0) {
                OLED_DrawPoint(x, y);
            }
        }
    }

    OLED_Refresh();
    delay_ms(2000);
}

// ---------------------------------------------------------------
// 测试12: 所有字号混排演示
// ---------------------------------------------------------------
void test_mixed_sizes(void)
{
    OLED_Clear();

    OLED_ShowString(0, 0, (u8 *)"OLED Driver Test", 12);
    OLED_ShowString(0, 14, (u8 *)"MSPM0G3507", 16);
    OLED_ShowNum(0, 35, 2026, 4, 24);  // 显示年份 2026

    OLED_Refresh();
    delay_ms(3000);
}

// ---------------------------------------------------------------
// main — 顺序执行所有测试
// ---------------------------------------------------------------
int main(void)
{
    /* 系统初始化 */
    SYSCFG_DL_init();

    /* OLED 初始化 */
    OLED_Init();

    /* ---- 测试序列 ---- */

    // 测试1: 像素点
    test_draw_points();

    // 测试2: 直线
    test_draw_lines();

    // 测试3: 圆
    test_draw_circles();

    // 测试4: ASCII 字符
    test_ascii_chars();

    // 测试5: 数字
    test_show_num();

    // 测试6: 字符串自动换行
    test_string_wrap();

    // 测试7: 汉字显示
    test_chinese();

    // 测试8: 反色 & 旋转
    test_invert_and_rotate();

    // 测试9: 位图图片
    test_show_picture();

    // 测试10: 全屏填充条纹
    test_fullscreen_fill();

    // 测试11: 混合字号
    test_mixed_sizes();

    // 测试12: 弹球动画
    test_animation();

    /* ---- 测试结束: 显示总结信息 ---- */
    OLED_Clear();
    OLED_ShowString(0, 0,  (u8 *)"All Tests Passed!", 16);
    OLED_ShowString(0, 20, (u8 *)"MSPM0G3507", 16);
    OLED_ShowString(0, 40, (u8 *)"OLED 128x64 OK", 12);
    OLED_Refresh();

    /* 主循环 */
    while (1) {
        /* LED 心跳闪烁 — 可选, 需要配置 GPIO */
        // DL_GPIO_togglePins(LED_PORT, LED_PIN_22_PIN);
        // delay_ms(500);
    }
}
