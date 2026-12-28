#ifndef HWDATAACCESS_H
#define HWDATAACCESS_H

#ifdef __cplusplus
extern "C" {
#endif
	

/* 硬件配置 */
#define HW_USE_HARDWARE 1

#if HW_USE_HARDWARE
  #define HW_USE_RTC    1
  #define HW_USE_BLE    1
  #define HW_USE_BAT    1
  #define HW_USE_LCD    1
  #define HW_USE_IMU    1
  #define HW_USE_AHT21  1
  #define HW_USE_SPL06  1
  #define HW_USE_LSM303 1
  #define HW_USE_EM7028 1
#endif

	
	
/* 头文件 */

#include "stdint.h"
#include <stdbool.h>

#if HW_USE_RTC
  #include "rtc.h"
#endif

#if HW_USE_BAT
  #include "Power.h"
#endif

#if HW_USE_LCD
  #include "LCD.h"
#endif

#if HW_USE_AHT21
  #include "AHT21.h"
#endif

#if HW_USE_SPL06
  #include "SPL06_001.h"
#endif

#if HW_USE_LSM303
  #include "LSM303.h"
#endif

#if HW_USE_EM7028
  #include "em70x8.h"
#endif

#if HW_USE_IMU
  #include "MPU6050.h"
  #include "inv_mpu.h"
  #include "inv_mpu_dmp_motion_driver.h"
#endif

/* 类型定义 */
 /* RTC 日期和时间结构体。 */
typedef struct
{
    uint8_t WeekDay;    /*!< RTC 星期，取值参见 @ref RTC_WeekDay_Definitions */

    uint8_t Month;      /*!< RTC 月份（BCD 格式），取值参见 @ref RTC_Month_Date_Definitions */

    uint8_t Date;       /*!< RTC 日期，范围 1～31。 */

    uint8_t Year;       /*!< RTC 年份，范围 0～99。 */

    uint8_t Hours;      /*!< RTC 小时，12 小时制取值为 0～12，24 小时制取值为 0～23。 */

    uint8_t Minutes;    /*!< RTC 分钟，范围 0～59。 */

    uint8_t Seconds;    /*!< RTC 秒钟，范围 0～59。 */

} HW_DateTimeTypeDef;

/* RTC 接口定义。 */
typedef struct
{
    void (*GetTimeDate)(HW_DateTimeTypeDef *nowdatetime);
    void (*SetDate)(uint8_t year, uint8_t month, uint8_t date);
    void (*SetTime)(uint8_t hours, uint8_t minutes, uint8_t seconds);
    uint8_t (*CalculateWeekday)(uint8_t setyear, uint8_t setmonth, uint8_t setday, uint8_t century);
} HW_RTC_InterfaceTypeDef;


/* 电源接口定义。 */
typedef struct
{
    uint8_t power_remain;

    void (*Init)(void);
    void (*Shutdown)(void);
    uint8_t (*BatCalculate)(void);
} HW_Power_InterfaceTypeDef;

/* LCD 接口定义。 */
typedef struct
{
    void (*SetLight)(uint8_t dc);
} HW_LCD_InterfaceTypeDef;

/* AHT21 温湿度传感器接口定义。 */
typedef struct
{
  uint8_t ConnectionError;
  uint8_t temperature;
  uint8_t humidity;
  uint8_t (*Init)(void);
  void (*GetHumiTemp)(float *humi, float *temp);
} HW_AHT21_InterfaceTypeDef;

/* SPL06-001 气压计接口定义。 */
typedef struct
{
  uint8_t ConnectionError;
  uint16_t altitude;
  uint8_t (*Init)(void);

} HW_Barometer_InterfaceTypeDef;


/* LSM303 电子罗盘接口定义。 */
typedef struct
{
  uint8_t ConnectionError;
  uint16_t direction;
  uint8_t (*Init)(void);
  void (*Sleep)(void);

} HW_Ecompass_InterfaceTypeDef;

/* EM7028 心率传感器接口定义。 */
typedef struct
{
  uint8_t ConnectionError;
  uint8_t HrRate;
  uint8_t SPO2;
  uint8_t (*Init)(void);
  void (*Sleep)(void);

} HW_HRmeter_InterfaceTypeDef;

/* IMU 抬腕状态定义。 */
#define WRIST_UP 1
#define WRIST_DOWN 0

/* IMU 接口定义。 */
typedef struct
{
    uint8_t ConnectionError;
    uint16_t Steps;
    uint8_t wrist_state;
    uint8_t wrist_is_enabled;

    uint8_t (*Init)(void);
    void (*WristEnable)(void);
    void (*WristDisable)(void);
    uint16_t (*GetSteps)(void);
    int (*SetSteps)(unsigned long count);
} HW_IMU_InterfaceTypeDef;

//------------------------------------------------------------
/* 硬件接口结构体定义。 */
typedef struct
{
    HW_RTC_InterfaceTypeDef RealTimeClock;
    HW_Power_InterfaceTypeDef Power;
    HW_LCD_InterfaceTypeDef LCD;
	  HW_AHT21_InterfaceTypeDef AHT21;
	  HW_Barometer_InterfaceTypeDef Barometer;
    HW_Ecompass_InterfaceTypeDef Ecompass;
    HW_HRmeter_InterfaceTypeDef HR_meter;
	  HW_IMU_InterfaceTypeDef IMU;
} HW_InterfaceTypeDef;


/* 外部变量 */
extern HW_InterfaceTypeDef HWInterface;
 
	#ifdef __cplusplus

} /*extern "C"*/

#endif

#endif







































