/*$T \app_task.h GC 1.150 2017-03-20 23:11:52 */
/*$F
 **********************************************************************************************************
 *
 *   app_timer.h :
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
#ifndef _APP_TIMER_H_
#   define _APP_TIMER_H_
#   ifdef __cplusplus
extern "C"
{
#   endif
#   include "tnsos_timer_defs.h"
#   include "tnsos_timer.h"


SOS_TIMER_DECLARE_TASK_TIMER(APP_ID);
SOS_TIMER_DECLARE_TASK_TIMER(TIMEING);

//  Timer IDs for App timer
#   define SOS_TASK_KEY_INTERVAL                (1 << 1)
#   define SOS_TASK_MOTO_INTERVAL       		(1 << 0)

//  Timer IDs for Timing timer
#   define SOS_UART1_END_TIMING                    (1 << 0)
#   define SOS_UART2_END_TIMING                    (1 << 1)
//#   define SOS_MEM_TIMING                       (1 << 1)


/*  Functions  */
void AppTimerIsr(void);
SOS_TIMER_DECLARE_FUNCTION(APP_ID, SOS_TASK_KEY_INTERVAL);
SOS_TIMER_DECLARE_FUNCTION(APP_ID, SOS_TASK_MOTO_INTERVAL);


//SOS_TIMER_DECLARE_FUNCTION(APP_ID, SOS_TIMER_UART_RX_TIMEOUT);
//SOS_TIMER_DECLARE_FUNCTION(APP_ID, SOS_TIMER_PRGBS_UPDATE_INTERVAL);
//SOS_TIMER_DECLARE_RELOAD_FUNCTION(APP_ID, SOS_TIMER_PRGBS_UPDATE_INTERVAL);

SOS_TIMER_DECLARE_FUNCTION(TIMEING, SOS_UART1_END_TIMING);
SOS_TIMER_DECLARE_FUNCTION(TIMEING, SOS_UART2_END_TIMING);

#   ifdef __cplusplus
}
#   endif
#endif
