#include "tnsos_timer.h"
#include "app_timer.h"
#include "moto_task.h"
device_Type device_control;

uint8_t rf_receive[BYTE_LEN_DRV+1];
void DeviceInit(void)
{
	device_control.led_level = 0;
	LED_OUT_DRV_OFF();
	MOTO1_STOP();
}
//-----------------------------------------------------------------------------/
//名	称:TNsosTaskEvent_t MotoProcessTask(TNsosTaskEvent_t events)
//描	述:按键处理函数2ms调用一次
//输入参数:无
//输出参数:无
//-----------------------------------------------------------------------------/
TNsosTaskEvent_t MotoProcessTask(TNsosTaskEvent_t events)
{
	static uint16_t led_temp = 0;
	if (events & SOS_EVENT_MOTO_PROCESS)
	{
		MotoControl();
		if(device_control.led_level == 0)
		{
			LED_OUT_DRV_OFF();
		}
		else
		{
			LED_OUT_DRV_ON();
		}
//		if(device_control.fan_control)
//		{
//			FAN_OUT_DRV_ON();
//		}
//		else
//		{
//			FAN_OUT_DRV_OFF();
//		}
//		if(device_control.stzn_control)
//		{
//			STZN_OUT_DRV_ON();
//		}
//		else
//		{
//			STZN_OUT_DRV_OFF();
//		}
//		if(device_control.heat_control)
//		{
//			HEAT_OUT_DRV_ON();
//		}
//		else
//		{
//			HEAT_OUT_DRV_OFF();
//		}
		return events ^ SOS_EVENT_MOTO_PROCESS;
	}
	return 0;
}


