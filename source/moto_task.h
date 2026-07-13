#ifndef _MOTO_TASK_H_
#   define _MOTO_TASK_H_
#   ifdef __cplusplus
extern "C"
{
#   endif
#   include "tnsos.h"
#   include "tnsos_task.h"
#	include "moto_mos_4.h"
#	include "rf433.h"

//typedef struct{
//	uint16_t save_flg;
//	uint16_t location;
//}save_buf_Type;
//typedef union{
//	save_buf_Type num_buf;
//	uint8_t data_buf[4];
//}save_Type;	

typedef struct{
	uint16_t led_level;//LED无极调光
	uint8_t	 fan_control:1;//风干
	uint8_t	 heat_control:1;//烘干
	uint8_t	 stzn_control:1;//杀菌
}device_Type;


	
//#define RESET_PWM_DRV		500
//#define MAX_PWM_DRV			1000
//#define STOP_PWM_DRV		300
#define LED_OUT_DRV_ON() 		GPIO_Pins_Set(GPIOA,GPIO_PIN_13)
#define LED_OUT_DRV_OFF() 		GPIO_Pins_Reset(GPIOA,GPIO_PIN_13)
//#define	FAN_OUT_DRV_ON()	GPIO_Pins_Set(GPIOA,GPIO_PIN_3)
//#define	FAN_OUT_DRV_OFF()	GPIO_Pins_Reset(GPIOA,GPIO_PIN_3)
//#define	STZN_OUT_DRV_ON()	GPIO_Pins_Set(GPIOA,GPIO_PIN_1)
//#define	STZN_OUT_DRV_OFF()	GPIO_Pins_Reset(GPIOA,GPIO_PIN_1)
//#define	HEAT_OUT_DRV_ON()	GPIO_Pins_Set(GPIOB,GPIO_PIN_0)
//#define	HEAT_OUT_DRV_OFF()	GPIO_Pins_Reset(GPIOB,GPIO_PIN_0)

//  Event IDs for App task
#   define SOS_EVENT_MOTO_PROCESS     (1 << 0)

extern device_Type device_control;
extern uint8_t rf_receive[BYTE_LEN_DRV+1];
//extern save_Type save_num;
//void FLASH_Program(save_Type * temp);
void DeviceInit(void);
TNsosTaskEvent_t MotoProcessTask(TNsosTaskEvent_t events);

#   ifdef __cplusplus
}
#   endif
#endif




