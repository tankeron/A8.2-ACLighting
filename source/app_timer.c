/*$T \app_timer.c GC 1.150 2017-03-21 22:18:37 */
/*$F
**********************************************************************************************************
*
*   app_timer.c :
*
*   Created by Yang Min on Sept. 18th, 2016
*
*   Contributors : Yang Min <minyang@sounddragon.com> from Sept. 2016
*
*   Copyright (C) 2014-2016 Changzhou Sound Dragon Electronics & Acoustics Co., Ltd. All rights reserved.
*
**********************************************************************************************************
*                                                                                         Version 1.0.0.1
*/
#include "tnsos.h"
#include "tnsos_task.h"
#include "teranovo_lib.h"
#include "app_timer.h"
#include "key_task.h"
#include "moto_task.h"
#include "uart_cfg.h"
////#include "hall_test.h"
//#include "i_bus_task.h"

SOS_TIMER_DEFINE_TASK_TIMER(APP_ID);
SOS_TIMER_DEFINE_TASK_TIMER(TIMEING);    //定义一个nTNsosTimer##APP_ID的变量 char型的

#define SOS_UART1_END_TIMING_VALUE   20-1  	// Uint: 1ms 1*5=5MS
SOS_TIMER_DEFINE_BYTE_VAR(TIMEING, SOS_UART1_END_TIMING);
SOS_TIMER_DEFINE_FUNCTION(TIMEING, SOS_UART1_END_TIMING, SOS_UART1_END_TIMING_VALUE)

#define SOS_UART2_END_TIMING_VALUE   20-1  	// Uint: 1ms 1*5=20MS
SOS_TIMER_DEFINE_BYTE_VAR(TIMEING, SOS_UART2_END_TIMING);
SOS_TIMER_DEFINE_FUNCTION(TIMEING, SOS_UART2_END_TIMING, SOS_UART2_END_TIMING_VALUE)

#define SOS_TASK_KEY_VALUE   10-1          // Uint: 1ms  *20=20MS
SOS_TIMER_DEFINE_BYTE_VAR(APP_ID, SOS_TASK_KEY_INTERVAL);
SOS_TIMER_DEFINE_FUNCTION(APP_ID, SOS_TASK_KEY_INTERVAL, SOS_TASK_KEY_VALUE)

#define SOS_TASK_MOTO_VALUE   2-1          // Uint: 1ms  *2=2MS
SOS_TIMER_DEFINE_BYTE_VAR(APP_ID, SOS_TASK_MOTO_INTERVAL);
SOS_TIMER_DEFINE_FUNCTION(APP_ID, SOS_TASK_MOTO_INTERVAL, SOS_TASK_MOTO_VALUE)


/* TODO: add comment */
void AppTimerIsr(void)
{
//   GPIO_Pin_Toggle(GPIOA,GPIO_PIN_13);
	if (osIsTimerDue(APP_ID, SOS_TASK_KEY_INTERVAL))//按键扫描的任务
	{
		osSetTaskEvent(SOS_TASK_ID_KEY, SOS_EVENT_KEY_PROCESS);
		osReloadTimerEx(APP_ID, SOS_TASK_KEY_INTERVAL, SOS_TASK_KEY_VALUE);
	}
	if (osIsTimerDue(APP_ID, SOS_TASK_MOTO_INTERVAL))//马达控制任务
	{
		osSetTaskEvent(SOS_TASK_ID_MOTO, SOS_EVENT_MOTO_PROCESS);
		osReloadTimerEx(APP_ID, SOS_TASK_MOTO_INTERVAL, SOS_TASK_MOTO_VALUE);
	}
//	if (osIsTimerDue(APP_ID, SOS_TASK_I_BUS_INTERVAL))//总线通讯的任务
//	{
//		osSetTaskEvent(SOS_TASK_ID_I_BUS, SOS_EVENT_I_BUS);
//		osReloadTimerEx(APP_ID, SOS_TASK_I_BUS_INTERVAL, SOS_TASK_I_BUS_VALUE);
//	}
	if (osIsTimerDue(TIMEING, SOS_UART1_END_TIMING))
    {
		rx_len1 = rx_index;
		rx_index = 0;
		receive_flg = 1;
        osStopTimer(TIMEING, SOS_UART1_END_TIMING);
    }
    if (osIsTimerDue(TIMEING, SOS_UART2_END_TIMING))
    {
		rx_len2 = rx2_index;
		rx2_index = 0;
		receive2_flg = 1;
        osStopTimer(TIMEING, SOS_UART2_END_TIMING);
    }
}
