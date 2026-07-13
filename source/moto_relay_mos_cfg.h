#ifndef _MOTO_RELAY_MOS_CFG_H_
#   define _MOTO_RELAY_MOS_CFG_H_
#   ifdef __cplusplus
extern "C"
{
#   endif
#	include "tnsos.h"
//********PID参数***********
#define PROPORTION_NUM_DRV	2000
#define INTEGRAL_NUM_DRV	2500
//***************************
#define MOTO_PWM_START_N_DRV  		12//必须要跟 hell_new_cfg.h的PWM_START_N_DRV一致
//#define CONVERT_TIME_DRV		500//1S
#define CONVERT_TIME_DRV		100//200mS
////************一线天 两对极磁环******************
#define	HIDE_LOCATION_C_DRV			(16*2)
#define	SPRINGBACK_LOCATION_C_DRV	(20*2)//930反弹时间减少
#define	INTERVAL_LOCATION_C_DRV		(10*2)//50
//#define	MAX_LOCATION_C_DRV			(7690*2) //1040            DL35KG
#define	MAX_LOCATION_C_DRV			(7089*2)//1180// 每次上升到顶	PS25KG35KG 无晾晒位
//#define	MAX_LOCATION_C_DRV			(8242*2)//1180//(7690*2)		PS35KG
//#define	MIN_LOCATION_C_DRV			0//每次上升到顶 PS 25KG和35KG
#define	MIN_LOCATION_C_DRV			(620*2)//每次上升到顶 35KG
#define TOP_LOCATION_DRV			(100*2)//顶端减速的位置
//************二代一线天 六对极磁环*******************
//#define	SPRINGBACK_LOCATION_C_DRV	66
//#define	INTERVAL_LOCATION_C_DRV		4
//#define	MAX_LOCATION_C_DRV			490
//#define	MIN_LOCATION_C_DRV			44
//************全功能 两对极磁环*******************
//#define	SPRINGBACK_LOCATION_C_DRV	859
//#define	INTERVAL_LOCATION_C_DRV		46
//#define	MAX_LOCATION_C_DRV			6301
//#define	MIN_LOCATION_C_DRV			573

////*********单边采集***********************
////************两对极磁环******************
//#define	SPRINGBACK_LOCATION_C_DRV	465
//#define	INTERVAL_LOCATION_C_DRV		25
//#define	MAX_LOCATION_C_DRV			3411
//#define	MIN_LOCATION_C_DRV			310
////************三对极磁环*******************
//#define	SPRINGBACK_LOCATION_C_DRV	33
//#define	INTERVAL_LOCATION_C_DRV		2
//#define	MAX_LOCATION_C_DRV			245
//#define	MIN_LOCATION_C_DRV			22

#define RESET_PWM_DRV	800
#define MAX_PWM_DRV		1001
#define STOP_PWM_DRV	50
#define OFF_PWM_DRV		0//1000
#define UNIT_PWM_DRV	6

#define HALL_TEST_PWM_DRV		300		//霍尔检测的PWM阀值
#define MOTO_SPEED_DRV			1000//1280//	//计数1为2uS马达控制速度 2650转/分钟  两对极霍尔，每个边沿都要计数一圈8个2650转/分钟
#define TOP_SPEED_DRV			3750	//计数1为2uS马达控制速度 2650转/分钟  两对极霍尔，每个边沿都要计数一圈8个1000转/分钟 25KG
//#define TOP_SPEED_DRV			1415	//计数1为2uS马达控制速度 2650转/分钟  两对极霍尔，每个边沿都要计数一圈8个1000转/分钟 35KG
#define TEST_CURRENT_SPEED_DRV	1200//1470//	//达到设定转速2550转开始检测电流
#define TEST_OVERLOAD_TIME_DRV  700//3000//   延迟检测电流时间

#define HALL_CHARGE_TIME_REST_DRV	8000

#define ERR_CURRENT_N_DRV				300//100MS
//#define TEST_VOLTAGE_MAX_DRV			1392//2.3A  放大倍速34倍 40KG  OK//PS25KG
//#define TEST_VOLTAGE_MAX_DRV			1281//2.3A  放大倍速34倍 40KG  OK
//#define TEST_VOLTAGE_MAX_DRV			2010///3.6A  放大倍速34倍 35KG
#define TEST_VOLTAGE_MAX_DRV			1675///3A  放大倍速34倍 PS T字形35KG
#define RESET_VOLTAGE_MAX_DRV			700//835	//1A  放大倍速34倍
#define CURRENT_DELAY_DRV				3

//*******************第一版保护参数**********************
//#define CURRENT_NUM_DRV					60//遇阻回弹的电流BUF长度
//#define OVERLOAD_CURRENT_DRV			40//遇阻回弹的电流值 5KG
//#define OVERLOAD_CURRENT_MAX_DRV		80//40//遇阻回弹的电流值 15KG
//#define OVERLOAD_NUM_DRV				55//遇阻回弹的电流次数
//*******************定稿改善参数*******************************
//#define CURRENT_NUM_DRV					230//60//遇阻回弹的电流BUF长度
//#define OVERLOAD_CURRENT_DRV			20//23//25//遇阻回弹的电流值 5KG
//#define OVERLOAD_CURRENT_MAX_DRV		23//25//40//遇阻回弹的电流值 15KG
//#define OVERLOAD_NUM_DRV				210//55//遇阻回弹的电流次数
//#define TOP_OVERLOAD_NUM_DRV			100//遇阻回弹的电流次数
////*******************3C改善参数*******************************
#define CURRENT_NUM_DRV					230//60//遇阻回弹的电流BUF长度
#define OVERLOAD_CURRENT_DRV			50//25//遇阻回弹的电流值 5KG
#define OVERLOAD_CURRENT_MAX_DRV		50//25//40//遇阻回弹的电流值 15KG
#define OVERLOAD_NUM_DRV				220//210//55//遇阻回弹的电流次数
#define TOP_OVERLOAD_NUM_DRV			100//遇阻回弹的电流次数

//#define ERR_LOCATION_DRV				(MIN_LOCATION_C_DRV+532)//接近晾晒位20CM的地方触发灵敏遇阻  普通版有晾晒位置
#define ERR_LOCATION_DRV				(TOP_LOCATION_DRV)//接近晾晒位20CM的地方触发灵敏遇阻  T字版 无晾晒位

//#define MOTO1_L_DRV(n) 	    TIM_Compare3_Set(TIM1, (uint16_t)((uint32_t)n*2730/1000u))  //TIM_Compare3_Set(TIM1, (uint16_t)((uint32_t)n*1364/1000u))                               
//#define MOTO1_R_DRV(n) 		TIM_Compare4_Set(TIM1, (uint16_t)((uint32_t)n*2730/1000u))//TIM_Compare4_Set(TIM1, (uint16_t)((uint32_t)n*1364/1000u))  
//#define MOTO1_L_DRV(n) 	    TIM_Compare3_Set(TIM1, (uint16_t)((uint32_t)n*1364/1000u))                             
//#define MOTO1_R_DRV(n) 		TIM_Compare4_Set(TIM1, (uint16_t)((uint32_t)n*1364/1000u))     
#define MOTO1_L_DRV(n) 	    TIM_Compare3_Set(TIM1, (uint16_t)((uint32_t)n*1364/1000u))                             
#define MOTO1_R_DRV(n) 		TIM_Compare4_Set(TIM1, (uint16_t)((uint32_t)n*1364/1000u))   

#define AD_ID1_DRV		0
#define AD_ID2_DRV		1
#define AD_ID3_DRV		2

#define AD_NUM_LEN_DRV	5//单个通道的AD缓存长度
	
#define MOTO_LEG	0

//#define PWM_MAX_DRV	80
//#define PWM_MIN_DRV	30//从30%启动和停止
	
//#define MOTO_PWM_SET_DRV(n,m,l)		MotoPwmSet(n,m.l)
#define MOTO_STATUS_STOP_DRV		0
#define MOTO_STATUS_BRAKE_DRV		1
#define MOTO_STATUS_BRAKE_START_DRV	2
#define MOTO_STATUS_UP_DRV			3
#define MOTO_STATUS_DOWN_DRV		4

#define MOTO_MIN_LOCATION_DRV		0//200
#define MOTO_MAX_LOCATION_DRV		0xffff//14337
#define MOTO_LOCATION_BUFFER_DRV	20
	


#   ifdef __cplusplus
}
#   endif
#endif
