/*$T \tnsos_timer_cfg.h GC 1.150 2016-09-29 22:36:33 */
/*$F
 **********************************************************************************************************
 *
 *   tnsos_timer_cfg.h :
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
#ifndef _TNSOS_TIMER_CFG_H_
#   define _TNSOS_TIMER_CFG_H_
#   ifdef __cplusplus
extern "C"
{
#   endif
#   include "tnsos_timer_defs.h"

typedef unsigned char   TNsosTimerFlags_t;
#   define SOS_TASK_NUMBER_OF_TIMERS           2

// Param for watchdog
#   define SOS_TIMER_WATCHDOG_RESET_VALUE      250  // Unit: 2ms
SOS_TIMER_DECLARE_BYTE_VAR(TERANOVO_LIB_ID, SOS_TIMER_WATCHDOG_RESET);
#   ifdef __cplusplus
}
#   endif
#endif
