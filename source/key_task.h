#ifndef _KEY_TASK_H_
#   define _KEY_TASK_H_
#   ifdef __cplusplus
extern "C"
{
#   endif
#include "tnsos.h"
#include "tnsos_task.h"
#include "key_scan.h"
#include "uart_cfg.h"
#define LOCATION_SAVE_TIME	200//2s

#define	HEAT_MAX_TIMING		120//分钟
#define	FAN_MAX_TIMING		120//分钟
#define	STZN_MAX_TIMING		30//分钟

//**********语音模块***************************
#define SPEAK_HEADER1	0XA5
#define SPEAK_HEADER2	0XFA

#define BUF_SPEAK_CMD		vtemp[i+4]

	enum SPEAK_CMD_TYPE{
	SPEAK_CMD_ASK=0x01,      			//应答
	SPEAK_CMD_LIGHTING_ON,      			//照明开命令
	SPEAK_CMD_LIGHTING_OFF,      			//照明关命令
	SPEAK_CMD_FAN_ON,      			//风扇开命令
    SPEAK_CMD_FAN_OFF,      		//风扇关命令
    SPEAK_CMD_HEAT_ON,      			//烘干开命令
	SPEAK_CMD_HEAT_OFF,      			//烘干关命令
	SPEAK_CMD_STZN_ON,      			//消毒开命令
	SPEAK_CMD_STZN_OFF,      			//消毒关命令
	SPEAK_CMD_AIRER_UP,      			//衣架上升命令
	SPEAK_CMD_AIRER_STOP,      			//衣架停止命令
	SPEAK_CMD_AIRER_DOWN,      			//衣架下降命令
	SPEAK_CMD_AIRER_ALL_STOP=0x0e,      		//衣架全关命令
	SPEAK_CMD_AIRER1_UP=0x11,      			//前衣架上升命令
	SPEAK_CMD_AIRER1_DOWN,      		//前衣架下降命令
	SPEAK_CMD_AIRER1_STOP,      		//前衣架停止命令
	SPEAK_CMD_AIRER2_UP,      			//后衣架上升命令
	SPEAK_CMD_AIRER2_DOWN,      		//后衣架下降命令
	SPEAK_CMD_AIRER2_STOP,      		//后衣架停止命令
	SPEAK_CMD_AIRER_ORIGIN,      		//衣架上升到顶
	SPEAK_CMD_MIN_STROKE,      			//小行程1米1
	SPEAK_CMD_MAX_STROKE,      			//小行程1米5
	SPEAK_CMD_LUMIN_UP,      			//亮度增加
	SPEAK_CMD_LUMIN_DOWN,      			//亮度减少
    };

	enum REPORT_TYPE{
	REPORT_LIGHTING_ON=2,      			//照明开命令
	REPORT_LIGHTING_OFF,      			//照明关命令
	REPORT_FAN_ON,      			//风扇开命令
    REPORT_FAN_OFF,      		//风扇关命令
    REPORT_HEAT_ON,      			//烘干开命令
	REPORT_HEAT_OFF,      			//烘干关命令
	REPORT_STZN_ON,      			//消毒开命令
	REPORT_STZN_OFF,      			//消毒关命令
	REPORT_AIRER_UP,      			//衣架上升命令
	REPORT_AIRER_STOP,      			//衣架停止命令
	REPORT_AIRER_DOWN,      			//衣架下降命令
	REPORT_AIRER_ALL_STOP=0X0E,      		//衣架全关命令
	REPORT_AIRER_ORIGIN=0X20,      		//衣架上升到顶
	REPORT_AIRER_MAX,      				//衣架下降到最低停止运行，禁止杀毒
	REPORT_AIRER_YUZHU,      			//衣架遇阻保护
	REPORT_OVERLOAD1,      				//衣架过载1
	REPORT_OVERLOAD2,      				//衣架过载2
	REPORT_AIRER1_UP,      			//前衣架上升命令
	REPORT_AIRER1_DOWN,      		//前衣架下降命令
	REPORT_AIRER1_STOP,      		//前衣架停止命令
	REPORT_AIRER2_UP,      			//后衣架上升命令
	REPORT_AIRER2_DOWN,      		//后衣架下降命令
	REPORT_AIRER2_STOP=0x30,      		//后衣架停止命令
	REPORT_TAKEIN,      			//衣杆开始嵌入顶部
	REPORT_ALLOFF,      			//衣杆已经全关
	REPORT_LIGHTING_UP,      		//照明已增大
	REPORT_LIGHTING_DOWN,      		//照明已减少
	REPORT_TAKEIN_OVERLOAD
    };


//**********小米APP****************************
#define MI_CONFIG	0X000001FC		//bit0：自定义最佳位置		1
									//bit1：升降位置调整		0
									//bit2：照明功能			1
									//bit3：风干功能			1
									//bit4：烘干功能			1
									//bit5：消毒功能			1
									//bit6：一键关闭功能		1
									//bit7：照明亮度功能		1
									//bit8：遥控器管理功能		1
#if(MACHINE_MODE==1)	//单杆
#define MI_MODEL	"giot.airer.v1icdw\0"
#define MI_PID		"15699\0"
#else					//双杆
#define MI_MODEL	"giot.airer.v2icdw\0"
#define MI_PID		"17529\0"
#endif

#define BUF_MI_CMD		vtemp2[i+2]
#define BUF_MI_LEN_H	vtemp2[i+3]
#define BUF_MI_LEN_L	vtemp2[i+4]
//#define BUF_CAT_INFO_ID	vtemp[i+6]

#define MI_HEADER1	0XAA
#define MI_HEADER2	0X55
#define MI_END		0XFE

enum MI_ATT_TYPE{
	MI_ATT_NULL=0X00,
	MI_ATT_BOOL=0X01,
	MI_ATT_INT32=0X24,
	MI_ATT_FLOAT32=0X64
};
#if(MACHINE_MODE==1)	//单杆
enum MI_CONTROL_TYPE{
	MI_CONT_UP=1,
	MI_CONT_STOP,
	MI_CONT_DOWN,
	MI_CONT_UP_DOWN,
	MI_CONT_LOCATION1,
	MI_CONT_LOCATION2,
	MI_CONT_LOCATION3,
	MI_CONT_LOCATION4,
	MI_CONT_POWOFF,
	MI_CONT_PAIRING,
	MI_CONT_CLEAN,
	MI_CONT_UP_LONG
};
#else					//双杆
enum MI_CONTROL_TYPE{
	MI_CONT_ALL_UP=1,
	MI_CONT_ALL_STOP,
	MI_CONT_ALL_DOWN,
	MI_CONT_ALL_UP_DOWN,
	MI_CONT_1_UP,
	MI_CONT_1_STOP,
	MI_CONT_1_DOWN,
	MI_CONT_1_UP_DOWN,
	MI_CONT_2_UP,
	MI_CONT_2_STOP,
	MI_CONT_2_DOWN,
	MI_CONT_2_UP_DOWN,
	MI_CONT_LOCATION1,
	MI_CONT_LOCATION2,
	MI_CONT_LOCATION3,
	MI_CONT_LOCATION4,
	MI_CONT_POWOFF,
	MI_CONT_PAIRING,
	MI_CONT_CLEAN,
	MI_CONT_ALL_UP_LONG,
	MI_CONT_1_UP_LONG,
	MI_CONT_2_UP_LONG
};
#endif
enum MI_CMD_TYPE{
	MI_CMD_TX_ATT=0x00,      	//MCU发送属性命令
	MI_CMD_RX_ATT=0x01,      	//模组发送属性命令
	MI_CMD_READY=0x20,      		//模组启动完成
	MI_CMD_WIFI=0x21,      		//模组WIFI状态
    MI_CMD_QUERY=0X22,      	//模组查询
    MI_CMD_TEST=0x25,      		//模组产测
	MI_CMD_SET=0x41,      		//MCU设置mod和PID
	MI_CMD_CONNECT=0x43,      			//配网
    };

	enum MI_NET_STATUS{
		MI_NET_FAIL=0,			//未联网
		MI_NET_OK,				//已联网
		MI_NET_CONNECT,			//正在配网
	};
typedef struct{
	uint32_t err;//故障
	uint32_t set_location_all;
	uint32_t set_location_1;
	uint32_t set_location_2;
	uint32_t dull;//干燥功能
	uint32_t now_location_1;//当前1号杆的位置
	uint32_t now_location_2;//当前2号杆的位置
	uint8_t lighting;//照明
	uint32_t lumin;//亮度
	uint32_t custom_location_1;//自定义1号杆的位置
	uint32_t custom_location_2;//自定义2号杆的位置
	uint32_t timing;//定时值 bit0-bit7：消毒倒计时状态：0：未启用  bit8-bit15：风干倒计时状态  bit16-bit23：烘干倒计时
	uint32_t config;
	uint8_t stzn;//消毒
}machine_Type;
typedef struct{
	uint8_t mode_start;
	uint8_t net_status;
	machine_Type device;
	machine_Type last_device;
}machine_status_Type;

#define	AUTO_TIME	24000//4分钟
#define	AUTO_DELAY_TIME	24000//
//#define	AUTO_TIME	33000//5分半
//#define	AUTO_TIME	18000//3分钟
//#define	AUTO_TIME	12000//2分钟
//#define	AUTO_TIME	9000//1.5分钟

#define FLASH_PAGE_SIZE        ((uint16_t)0x200)
#define FLASH_WRITE_START_ADDR (uint32_t)0x08007400

#define ADDERS_FLASH	FLASH_WRITE_START_ADDR

#define LOCATION_FLASH_WRITE_START_ADDR (uint32_t)0x08007200
#define LOCATION_FLASH			LOCATION_FLASH_WRITE_START_ADDR

#define	PAIRING_TIME_MAX	3000//30S

#define BEEP_ON()			GPIO_Pins_Set(GPIOA,GPIO_PIN_3)
#define BEEP_OFF()			GPIO_Pins_Reset(GPIOA,GPIO_PIN_3)

#define KEY()	(GPIOA->PID&GPIO_PIN_4) 

#define KEY_YUZU_NUM  					    0x0001

//#define	CURRENT_MAX		1572	//2.4A  35KG上升的满载电流
//#define	CURRENT_ERR		1835	//2.8A  堵转异常电流

#define CMD_DELAY_T	30	//30*10MS = 300MS
typedef union{
uint8_t 	addrs[4];
uint32_t	add_word;
}addr_Type;
    
typedef struct{
	addr_Type addr_n;
	uint8_t rf_cmd;
	uint8_t pairing_flg:1;
	uint8_t new_cmd_flg:1;
}remote_Type;
	
#define BEEP_LONG_T		50//10ms周期，长鸣500ms
#define BEEP_SHORT_T	10//10ms周期，短鸣100ms
typedef struct{
  uint8_t 	beep_long;//蜂鸣长鸣次数
  uint8_t 	beep_short;//蜂鸣短鸣次数
  uint8_t 	beep_num_h:4;//蜂鸣周期 0xFF 持续 高4位为有效值,低4位为0，先蜂鸣长音。低4位为有效值,高4位为0，先蜂鸣短音。
  uint8_t 	beep_num_l:4;//蜂鸣周期 0xFF 持续 高4位为有效值,低4位为0，先蜂鸣长音。低4位为有效值,高4位为0，先蜂鸣短音。
}Beep_Type;

//  Event IDs for App task
#   define SOS_EVENT_KEY_PROCESS     (1 << 0)

extern uint16_t	pairing_time;
extern Beep_Type beep_buf;
extern remote_Type remote_data;
TNsosTaskEvent_t KeyProcessTask(TNsosTaskEvent_t events);

#   ifdef __cplusplus
}
#   endif
#endif

