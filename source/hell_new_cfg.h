#ifndef _RF433_CFG_H_
#   define _RF433_CFG_H_
#   ifdef __cplusplus
extern "C"
{
#   endif
#	include "tnsos.h"
#	include "moto_mos_4.h"

#define HALL_COUNT_DRV	TIM3->CNT
#define PWM_START_N_DRV			12//3圈，一圈4个
#define	PWM_START_DRV(n)		moto_control_data.moto_pwm_start[n]
#define HALL_CHARGE_TIME_DRV(n)	moto_control_data.hall_charge_time[n]

#define MOTO1_HALL_A_IO_DRV()	(GPIOA->PID&GPIO_PIN_15)  
#define MOTO1_HALL_B_IO_DRV()	(GPIOA->PID&GPIO_PIN_11)

#define MOTO1_HALL_CNT_DRV		moto_control_data.location[MOTO_N_1]
#   ifdef __cplusplus
}
#   endif
#endif
