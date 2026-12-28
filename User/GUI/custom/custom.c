/*
* Copyright 2023 NXP
* NXP Proprietary. This software is owned or controlled by NXP and may only be used strictly in
* accordance with the applicable license terms. By expressly accepting such terms or by downloading, installing,
* activating and/or otherwise using the software, you are agreeing that you have read, and that you agree to
* comply with and are bound by, such license terms.  If you do not agree to be bound by the applicable license
* terms, then you may not retain, install, activate or otherwise use the software.
*/


/* 头文件 */
#include <stdio.h>
#include "lvgl.h"
#include "custom.h"

/* 宏定义 */

/* 类型定义 */

/* 静态函数声明 */

/* 静态变量 */

/* 创建示例应用。 */
 
const uint8_t ui_LTimeOptions[6] = {10,15,20,30,45,60};
const uint8_t ui_OTimeOptions[6] = {15,20,25,35,50,65};
uint8_t ui_LightTimeVale = 10;
uint8_t ui_OffTimeVale = 15;
uint8_t ui_LightTimeSelected = 0;
uint8_t ui_OffTimeSelected = 0;

// 主页界面
uint8_t ui_LightSliderValue = 50;

void custom_init(lv_ui *ui)
{
    /* 在此添加自定义代码 */
}

