/*
* Copyright 2023 NXP
* NXP Proprietary. This software is owned or controlled by NXP and may only be used strictly in
* accordance with the applicable license terms. By expressly accepting such terms or by downloading, installing,
* activating and/or otherwise using the software, you are agreeing that you have read, and that you agree to
* comply with and are bound by, such license terms.  If you do not agree to be bound by the applicable license
* terms, then you may not retain, install, activate or otherwise use the software.
*/

/*
 * lv_conf_ext.h：自定义 LVGL 配置。
 * 创建日期：2023 年 2 月 8 日
 * 示例：
 *	#undef LV_FONT_FMT_TXT_LARGE
 *  #define LV_FONT_FMT_TXT_LARGE 1
 */

#ifndef LV_CONF_EXT_H
#define LV_CONF_EXT_H


/* 公共代码开始 */


/* 公共代码结束 */


#if LV_USE_GUIDER_SIMULATOR
/* 模拟器代码开始 */


/* 模拟器代码结束 */
#else
/* 开发板代码开始 */


/* 开发板代码结束 */	
#endif



#endif  /* LV_CONF_EXT_H */	