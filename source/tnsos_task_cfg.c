/*$T \tnsos_task_cfg.c GC 1.150 2016-10-23 22:31:59 */
/*$F
 **********************************************************************************************************
 *
 *   tnsos_task_cfg.c :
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
#include "tnsos_task.h"
#include "key_task.h"
#include "moto_task.h"
//#include "i_bus_task.h"

const pfnOsTaskEventHandler_T   fnTasksHdl[SOS_TASK_NUMBER_OF_TASKS] = { TNsosProcessLibEvents ,MotoProcessTask,KeyProcessTask};//,KeyProcessTask,MotoProcessTask,IBusTask };
