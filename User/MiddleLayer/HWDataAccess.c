#include "HWDataAccess.h"


/* RTC 相关函数 */
/**************************************************************************/
/* 根据日期计算星期。 */
/**************************************************************************/
uint8_t HW_weekday_calculate(uint8_t setyear, uint8_t setmonth, uint8_t setday, uint8_t century)
{
	int w;
	if (setmonth == 1 || setmonth == 2)
	{setyear--, setmonth += 12;}
	w = setyear + setyear / 4 + century / 4  + 26*(setmonth + 1)/10 + setday - 1 - 2 * century;
	while(w<0)
		w+=7;
	w%=7;
	w=(w==0)?7:w;
	return w;
}

/**************************************************************************/
/* 从硬件 RTC 读取日期和时间，写入 nowdatetime。 */
/**************************************************************************/
void HW_RTC_Get_TimeDate(HW_DateTimeTypeDef * nowdatetime)
{
	#if HW_USE_RTC
		if(nowdatetime !=NULL)
		{
			RTC_DateTypeDef nowdate;
            RTC_TimeTypeDef nowtime;
			HAL_RTC_GetTime(&hrtc, &nowtime, RTC_FORMAT_BIN);
			HAL_RTC_GetDate(&hrtc, &nowdate, RTC_FORMAT_BIN);
            nowdatetime->Year = nowdate.Year;
            nowdatetime->Month = nowdate.Month;
            nowdatetime->Date = nowdate.Date;
			nowdatetime->WeekDay = HW_weekday_calculate(nowdatetime->Year, nowdatetime->Month, nowdatetime->Date, 20);
            nowdatetime->Hours = nowtime.Hours;
            nowdatetime->Minutes = nowtime.Minutes;
            nowdatetime->Seconds = nowtime.Seconds;
		}
		
	#else
		nowdatetime->Year = 24;
		nowdatetime->Month = 6;
		nowdatetime->Date = 23;
		nowdatetime->WeekDay = 7;
		nowdatetime->Hours = 11;
		nowdatetime->Minutes = 59;
		nowdatetime->Seconds = 55;
	#endif
}
	
/**************************************************************************/
/* 将年、月、日写入硬件 RTC。 */
/**************************************************************************/
void HW_RTC_Set_Date(uint8_t year, uint8_t month, uint8_t date)
{
	#if HW_USE_RTC
		RTC_SetDate(year, month, date);
	#endif
}

/**************************************************************************/
/* 将时、分、秒写入硬件 RTC。 */
/**************************************************************************/
void HW_RTC_Set_Time(uint8_t hours, uint8_t minutes, uint8_t seconds)
{
	#if HW_USE_RTC
		RTC_SetTime(hours, minutes, seconds);
	#endif
}



/* 电源控制函数 */
/**************************************************************************/
/* 初始化电源。 */
/**************************************************************************/
void HW_Power_Init(void)
{
	#if HW_USE_BAT
		Power_Init();
	#endif
}

/**************************************************************************/
/* 关闭电源。 */
/**************************************************************************/
void HW_Power_Shutdown(void)
{
	#if HW_USE_BAT
		Power_DisEnable();
	#endif
}

/**************************************************************************/
/* 计算并返回电池剩余电量。 */
/**************************************************************************/
uint8_t HW_Power_BatCalculate(void)
{
	#if HW_USE_BAT
		return PowerCalculate();
	#endif
		return 0;
}

/* LCD 控制函数 */

/**************************************************************************/
/* 设置 LCD 背光亮度，dc 为亮度值。 */
/**************************************************************************/
void HW_LCD_Set_Light(uint8_t dc)
{
	#if HW_USE_LCD
		LCD_Set_Light(dc);
	#endif
}



/* 温湿度测量函数 */

/**************************************************************************/
/* 初始化 AHT21 温湿度传感器，成功返回 0。 */
/**************************************************************************/
uint8_t HW_AHT21_Init(void)
{
	#if HW_USE_AHT21
		return AHT_Init();
	#endif
		return -1;
}

/**************************************************************************/
/* 读取 AHT21 温湿度，分别写入 humi 和 temp。 */
/**************************************************************************/
void HW_AHT21_Get_Humi_Temp(float *humi, float *temp)
{
	#if HW_USE_AHT21
		if(!HWInterface.AHT21.ConnectionError)
			AHT_Read(humi,temp);
	#endif
}

/* SPL06-001 气压计函数 */

/**************************************************************************/
/* 初始化 SPL06-001 气压计，成功返回 0。 */
/**************************************************************************/
uint8_t HW_Barometer_Init(void)
{
	#if HW_USE_SPL06
		return SPL_init();
	#endif

	return -1;
}

/* LSM303 电子罗盘函数 */

/**************************************************************************/
/* 初始化 LSM303 电子罗盘，成功返回 0。 */
/**************************************************************************/
uint8_t HW_Ecompass_Init(void)
{
	#if HW_USE_LSM303
		return LSM303DLH_Init();
	#endif

	return -1;
}

/**************************************************************************/
/* 将 LSM303 电子罗盘设为休眠模式。 */
/**************************************************************************/
void HW_Ecompass_Sleep(void)
{
	#if HW_USE_LSM303
		LSM303DLH_Sleep();
	#endif
}

/* EM7028 心率传感器函数 */

/**************************************************************************/
/* 初始化 EM7028 心率传感器，成功返回 0。 */
/**************************************************************************/
uint8_t HW_HRmeter_Init(void)
{
	#if HW_USE_EM7028
		return EM7028_hrs_init();
	#endif

	return -1;

}

/**************************************************************************/
/* 将 EM7028 心率传感器设为休眠模式。 */
/**************************************************************************/
void HW_HRmeter_Sleep(void)
{
	#if HW_USE_EM7028
		EM7028_hrs_DisEnable();
	#endif
}

/* IMU 相关函数 */

/**************************************************************************/
/* 初始化 MPU6050，成功返回 0。 */
/**************************************************************************/
uint8_t HW_MPU_Init(void)
{
	#if HW_USE_IMU
		return mpu_dmp_init();
	#endif
	return -1;
}


/**************************************************************************/
/* 启用 MPU6050 抬腕唤醒。 */
/**************************************************************************/
void HW_MPU_Wrist_Enable(void)
{
	#if HW_USE_IMU
		HWInterface.IMU.wrist_is_enabled = 1;
	#endif
}


/**************************************************************************/
/* 禁用 MPU6050 抬腕唤醒。 */
/**************************************************************************/
void HW_MPU_Wrist_Disable(void)
{
	#if HW_USE_IMU
		HWInterface.IMU.wrist_is_enabled = 0;
	#endif
}


/**************************************************************************/
/* 读取 MPU 步数。 */
/**************************************************************************/
uint16_t HW_MPU_Get_Steps(void)
{
	#if HW_USE_IMU
		unsigned long STEPS = 0;
		if(!HWInterface.IMU.ConnectionError)
			dmp_get_pedometer_step_count(&STEPS);
		return (uint16_t)STEPS;
	#endif
		return 0;
}

/**************************************************************************/
/* 设置 MPU 步数，成功返回 0。 */
/**************************************************************************/
int HW_MPU_Set_Steps(unsigned long count)
{
	#if HW_USE_IMU
		if(!HWInterface.IMU.ConnectionError)
			return dmp_set_pedometer_step_count(count);
	#endif
		return -1;
}

//------------------------------------------------------------------
/* 外部变量 */
HW_InterfaceTypeDef HWInterface = {
    .RealTimeClock = {
        .GetTimeDate = HW_RTC_Get_TimeDate,
        .SetDate = HW_RTC_Set_Date,
        .SetTime = HW_RTC_Set_Time,
        .CalculateWeekday = HW_weekday_calculate
    },
    .Power = {
		.power_remain = 0,
		.Init = HW_Power_Init,
        .Shutdown = HW_Power_Shutdown,
		.BatCalculate = HW_Power_BatCalculate
    },
    .LCD = {
        .SetLight = HW_LCD_Set_Light
    },
	.AHT21 = {
		.ConnectionError = 1,
		.humidity = 67,
		.temperature = 26,
		.Init = HW_AHT21_Init,
		.GetHumiTemp = HW_AHT21_Get_Humi_Temp
	},
	.Barometer = {
		.ConnectionError = 1,
		.altitude = 19,
		.Init = HW_Barometer_Init,
	},
	.Ecompass = {
		.ConnectionError = 1,
		.direction = 45,
		.Init = HW_Ecompass_Init,
		.Sleep = HW_Ecompass_Sleep
	},
	.HR_meter = {
		.ConnectionError = 1,
		.HrRate = 0,
		.SPO2 = 99,
		.Init = HW_HRmeter_Init,
		.Sleep = HW_HRmeter_Sleep
	},
	.IMU = {
		.ConnectionError = 1,
		.Steps = 0,
		.wrist_is_enabled = 0,
		.wrist_state = WRIST_UP,
		.Init = HW_MPU_Init,
        .WristEnable = HW_MPU_Wrist_Enable,
        .WristDisable = HW_MPU_Wrist_Disable,
        .GetSteps = HW_MPU_Get_Steps,
		.SetSteps = HW_MPU_Set_Steps
    }
};
