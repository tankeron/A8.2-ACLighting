#ifndef _RF433_CFG_H_
#   define _RF433_CFG_H_
#   ifdef __cplusplus
extern "C"
{
#   endif
#	include "tnsos.h"

#define RF_433_MSB
#define	CHANNEL_NUM		0x01

//*******433接口定义************************
#define BYTE_LEN_DRV	5
#define RF_T_COUNT_DRV	TIM3->CNT

#define RF_HEAD_T_DRV 		80//误差160us
#define RF_T_DRV 			50//40//误差80us

#define RF_HEAD_1_DRV	2400//2us*2400 = 4.8ms
#define RF_HEAD_2_DRV	800//2us*800 = 1.6ms
#define RF_BIT0_1_DRV	175//2us*175 = 350us
#define RF_BIT0_2_DRV	350//2us*175 = 700us
#define RF_BIT1_1_DRV	350//2us*175 = 700us
#define RF_BIT1_2_DRV	175//2us*175 = 350us
//*******433接口定义************************
enum CMD_N{
	CMD_UP1=0X11,//上升1
	CMD_DOWN1=0X33,//下降1
	CMD_STOP1=0X55,//停止1
	CMD_UP2=0X12,//上升2
	CMD_DOWN2=0X13,//下降2
	CMD_ALL_UP=0X14,//同时升
	CMD_ALL_DOWN=0X15,//同时降
	CMD_POWE_OFF=0X70,//关机
	CMD_DISINFECT=0X73,//消毒
	CMD_HEAT=0X76,//烘干
	CMD_FAN=0X75,//风干
	CMD_LIGHTING=0X0F,//照明

	CMD_TAKE_IN1=0X44,//前杆收纳
	CMD_TAKE_IN2=0X45,//后杆收纳

	CMD_PAIRING=0X79,//配对
	CMD_SPEAK=0X80,//语音播报
	CMD_RESET=0XCD,	//复位 
	CMD_AUTO=0XD9	//自动交替晾晒

};
//#if(MACHINE_MODE==1)	//单杆
//enum CMD_N{
//	CMD_DISINFECT=0X73,//消毒
//	CMD_FAN=0X75,//风干
//	CMD_UP=0X11,//上升
//	CMD_TAKE_IN=0X44,//收纳
//	CMD_LIGHTING=0X0F,//照明
//	CMD_HEAT=0X76,//烘干
//	CMD_DOWN=0X33,//下降
//	CMD_POWE_OFF=0X70,//关机
//	CMD_STOP=0X55,//停止
//	CMD_PAIRING=0X79,//配对
//	CMD_SPEAK=0X80,//语音播报
//	CMD_UP_LITTLE=0X78,//轻抬上升
//	CMD_WIFI_RUN=0XB0,	//启动配网
//	CMD_RESET=0XCD,	//复位  P1长按
//	CMD_AUTO=0XD9	//自动交替晾晒
//};
//#else
//enum CMD_N{
//	CMD_UP1=0X11,//上升1
//	CMD_STOP1=0X55,//停止1
//	CMD_DOWN1=0X33,//下降1
//	CMD_LIGHTING=0X70,//照明
//	CMD_UP2=0X0F,//上升2
//	CMD_STOP2=0X73,//停止2
//	CMD_DOWN2=0X75,//下降2
//	CMD_ALL_UP=0X76,//同升

//	CMD_TAKE_IN=0X44,//收纳

//	CMD_PAIRING=0X79,//配对
//	CMD_SPEAK=0X80,//语音播报
//	CMD_UP_LITTLE=0X78,//轻抬上升
//	CMD_WIFI_RUN=0XB0,	//启动配网
//	CMD_RESET=0XCD,	//复位  P1长按
//	CMD_AUTO=0XD9	//自动交替晾晒
//};
//#endif

#   ifdef __cplusplus
}
#   endif
#endif
