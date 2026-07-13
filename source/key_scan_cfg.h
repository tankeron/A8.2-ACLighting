#ifndef _KEY_SCAN_CFG_H_
#   define _KEY_SCAN_CFG_H_
#   ifdef __cplusplus
extern "C"
{
#   endif
#	include "tnsos.h"
#define SHORT_KEY_JITTER_TIMER_DRV	10//消抖时间1*10ms=50ms
#define LONG_KEY_START_TIMER_DRV	100//长按键开始时间2*10ms=200ms
#define LONG_KEY_3S_TIMER_DRV		300//长按键3S时间30*10ms=3000ms
	
#   ifdef __cplusplus
}
#   endif
#endif
