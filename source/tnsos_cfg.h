#ifndef _TNSOS_CFG_H_
#   define _TNSOS_CFG_H_
#   ifdef __cplusplus
extern "C"
{
#   endif
#include "n32g003.h"
#include "n32g003_gpio.h"
#include "n32g003_uart.h"
#include "n32g003_rcc.h"
#include "n32g003_iwdg.h"
#include "n32g003_tim.h"
//#include "n32g003_adc.h"
    
#define IWDG_ReloadCounter()  IWDG_Key_Reload()   // 喂狗
    
#define WDT_INIT()  DBG_Peripheral_ON(PWR_DBG_IWDG);\
					IWDG_Write_Protection_Disable();\
					IWDG_Prescaler_Division_Set(IWDG_CONFIG_PRESCALER_DIV128);\
					IWDG_Counter_Reload(0xFF0);\
					IWDG_Key_Reload();\
                    IWDG_Enable()
                        // 0x007d   = 0.5s
                    //IWDG_Config(IWDG_CONFIG_PRESCALER_DIV128, 0xFF0) /* Timeout is equal to 1 / 32000 * 128 * 4080 = ~16s */
    
    
//#   include "build_config.h"
#   define TNSOS_WATCHDOG_ENABLED  HW_WATCHDOG_ENABLED
#   ifdef __cplusplus
}
#   endif
#endif
