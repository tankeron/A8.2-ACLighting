#ifndef _UART_CFG_H_
#   define _UART_CFG_H_
#   ifdef __cplusplus
extern "C"
{
#   endif
#	include "tnsos.h"
#include "teranovo_lib.h"
#include "tnsos_task.h"
#   include "tnsos_timer_defs.h"
#   include "tnsos_timer.h"	

typedef enum {
    emType_Polling = 0,  //轮询
    emType_IT,			//中断
    emType_DMA,			//DMA
    emType_Sync,		//同步
    emType_ASync,		//异步
    emType_Blocking,	//阻塞
    emType_NonBlocking,	//非阻塞
} EM_Type;
typedef struct {
    EM_Type     	type;  		// 轮询，中断，DMA
    EM_Type     	sync;       // 同步，异步
    bool        	block;      // 阻塞，非阻塞
    bool 			Process;	//处理
    bool 			Complete;	//完成
    uint16_t 			Cnt;		
    uint8_t* 			Ptr;
} UART_Process_TypeDef;


typedef struct {
    //UART_TypeDef*	UARTx;
    uint16_t 			idx;
    uint32_t 			syncTx;
    uint32_t 			syncRx;

    UART_Process_TypeDef *TxProcess;
    UART_Process_TypeDef *RxProcess;

} DRV_UART_INSTANT_TypeDef;
extern volatile uint8_t rx_len1;
extern volatile uint8_t rx_len2;

extern volatile UART_Process_TypeDef vUART1TxProcess;
extern volatile UART_Process_TypeDef vUART2TxProcess;


extern volatile uint8_t rx_index;
extern volatile uint8_t vtemp[50];
extern volatile uint8_t receive_flg;

extern volatile uint8_t rx2_index;
extern volatile uint8_t vtemp2[100];
extern volatile uint8_t receive2_flg;


extern void UartConfigInit(uint32_t bound);
extern void UartSendGroup(uint8_t* buf, uint16_t len);

extern void Uart2ConfigInit(uint32_t bound);
extern void Uart2SendGroup(uint8_t* buf, uint16_t len);
#   ifdef __cplusplus
}
#   endif
#endif
