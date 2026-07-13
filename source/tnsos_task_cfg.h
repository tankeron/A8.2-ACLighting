/*$T \tnsos_task_cfg.h GC 1.150 2017-03-20 18:44:17 */
/*$F
 **********************************************************************************************************
 *
 *   tnsos_event_cfg.h :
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
#ifndef _TNSOS_TASK_CFG_H_
#   define _TNSOS_TASK_CFG_H_
#   ifdef __cplusplus
extern "C"
{
#   endif
typedef unsigned char   TNsosTaskEvent_t;

enum { SOS_TASK_ID_TERANOVO_LIB = 0,SOS_TASK_ID_MOTO,SOS_TASK_ID_KEY};//, SOS_TASK_ID_KEY,SOS_TASK_ID_MOTO,SOS_TASK_ID_I_BUS};

#   define SOS_TASK_NUMBER_OF_TASKS    3
#   ifdef __cplusplus
}
#   endif
#endif
