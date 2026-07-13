/*$T \tnsos_timer_cfg.c GC 1.150 2016-09-29 22:36:45 */
/*$F
 **********************************************************************************************************
 *
 *   tnsos_timer_cfg.c :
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
#include "tnsos_timer.h"
#include "app_timer.h"

SOS_TIMER_DEFINE_BYTE_VAR(TERANOVO_LIB_ID, SOS_TIMER_WATCHDOG_RESET);
const pfnOsTaskTimerHandler_T   fnTimerHdl[SOS_TASK_NUMBER_OF_TIMERS] = { TNsosLibTimerIsr, AppTimerIsr };
