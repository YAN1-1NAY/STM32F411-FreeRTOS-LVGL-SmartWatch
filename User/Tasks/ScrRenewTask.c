#include "TaskInit.h"
#include "ScrRenewTask.h"
#include "main.h"
#include "lvgl.h"

// 传感器
#include "LSM303.h"
#include "em70x8.h"

extern osMessageQueueId_t Key_MessageQueue;

/* 屏幕刷新任务。 */
void ScrRenewTask(void *argument)
{
	uint8_t keystr = 0;
	while(1)
	{
		if(osMessageQueueGet(Key_MessageQueue,&keystr,NULL,0) == osOK)
		{
			// 按键 1 按下
			if(keystr == 1)
			{
				Page_Back(&guider_ui);
			}
			
			// 按键 2 按下
			else if(keystr == 2)
			{
				Page_Back_Bottom(&guider_ui);
			}
		}
		osDelay(10);
	}
}



