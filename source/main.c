/*******************************************************************************
* @项目名称 ：电动LYJ
* @软件版本 ：品盛单电机 一体集成式
* @硬件版本 ：国民技术
* @功能说明 ：1.改成驱动芯片调速，缓启停
              4.电机转速5300 转/分钟  磁环1对极 霍尔脉冲宽度5ms 交叉宽度2.5ms
* @版本更改说明 ：新PCB,继电器驱动脚改动，串口脚有更改
* @备注     ：		2.2 加入小米单杆APP和语音控制功能 双杆还未拆分
					24/12/16  霍尔方向修改（全功能和一线天 单杆）保护电流3.1A
					25/3/25  遇阻回弹修改，回弹距离改为之前的1/3，增加上升遇阻功能
					25/4/23  1.衣架上升过程中遇阻停止
							 2.抬杆运行改为抬杆的时候不动作，松开的时候开始上升。
							 3.衣架上升到顶后再抬杆触发对码功能。
					25/4/30  1.驱动改为芯片驱动。
							 2.霍尔检测程序优化。
					25/9/1   1.
							 2.增加遥控对码成功提示音。
							 3.遇阻开关改为触发状态，任何操作不允许运行。
				    25/10/12 1.改为一体集成式，IO口有改变
					25/10/16 1.马达驱动的代码使用moto_mos_4版本的
					26/1/31	 1.增加100HZ的滤波。
*******************************************************************************/
#include "tnsos.h"
#include "tnsos_task.h"
#include "app_timer.h"
#include "rf433.h"
#include "moto_task.h"
#include "key_task.h"
#include "hell_new_4.h"
#include "uart_cfg.h"
#define SYSTICK_1MS           ((uint32_t)1000)
#define SYSCLK_SRC_HSI48M     0
#define SYSCLK_SRC_HSI40M     1
//#include <string.h>

volatile uint16_t shut_ad = 0;
volatile uint8_t  shut_ad_test = 0;
uint8_t  pow_err = 0;

uint32_t adc_buf[8];
volatile uint32_t cnt = 0;



void DelayMs(uint32_t uldelay)
{
    cnt = 0;
    while(1) {
        if(cnt >= uldelay)
            break;
    }
}

void SWD_As_GPIO_Initialize(void)
{
    /* Define a structure of type GPIO_InitType */
    GPIO_InitType GPIO_InitStructure;

    RCC_APB_Peripheral_Clock_Enable(RCC_APB_PERIPH_IOPA);

    /* Assign default value to GPIO_InitStructure structure */
    GPIO_Structure_Initialize(&GPIO_InitStructure);

    /* Configure PA8(SWDIO) and PA9(SWCLK) as gpio */
    GPIO_InitStructure.Pin            = GPIO_PIN_9;
    GPIO_InitStructure.GPIO_Mode      = GPIO_MODE_OUT_PP;
    /* Initialize GPIO */
    GPIO_Peripheral_Initialize(GPIOA, &GPIO_InitStructure);
	GPIO_Pins_Reset(GPIOA,GPIO_PIN_9);
}

void RCC_Configuration(void)
{
	/* RCC_ADCHCLK_DIV1*/
	RCC_Hclk_Config(RCC_SYSCLK_DIV1);
    /* Enable GPIOA,TIM1,AFI0 clocks */
    RCC_APB_Peripheral_Clock_Enable(RCC_APB_PERIPH_BEEPER|RCC_APB_PERIPH_IOPA | RCC_APB_PERIPH_AFIO | RCC_APB_PERIPH_TIM1 | RCC_APB_PERIPH_AFIO|RCC_APB_PERIPH_TIM3);
    /* Enable ADC clocks */
	RCC_AHB_Peripheral_Clock_Enable(RCC_AHB_PERIPH_ADC);
	RCC_ADC_Clock_Config(RCC_ADC_DIV1);
    /* enable ADC 1M clock */
    RCC_ADC_1M_Clock_Config(RCC_ADC1MCLK_DIV48);
	
}

void NVIC_Configuration(void)
{
    NVIC_InitType NVIC_InitStructure;
	EXTI_InitType EXTI_InitStructure;

    /* Configure and enable ADC interrupt */
    NVIC_InitStructure.NVIC_IRQChannel                   = ADC_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelPriority           = 3;
    NVIC_InitStructure.NVIC_IRQChannelCmd                = ENABLE;
    NVIC_Initializes(&NVIC_InitStructure);
//	/* Configure key EXTI line */
//    EXTI_InitStructure.EXTI_Line    = EXTI_LINE11;
//    EXTI_InitStructure.EXTI_Mode    = EXTI_Mode_Interrupt;
//    EXTI_InitStructure.EXTI_Trigger = EXTI_Trigger_Rising_Falling; //双边延
//    EXTI_InitStructure.EXTI_LineCmd = ENABLE;
//    EXTI_Peripheral_Initializes(&EXTI_InitStructure);

//    /* Set key input interrupt priority */
//    NVIC_InitStructure.NVIC_IRQChannel                   = EXTI4_17_IRQn;
//    NVIC_InitStructure.NVIC_IRQChannelPriority           = 0;
//    NVIC_InitStructure.NVIC_IRQChannelCmd                = ENABLE;
//    NVIC_Initializes(&NVIC_InitStructure);
}
/**
*\*\name   RCC_MCO_Pin_Config.
*\*\brief  Selects HSI as System clock source and configure HCLK, PCLK
*\*\         prescalers.
*\*\parm  src:
*\*\        - SYSCLK_SRC_HSI48M 
*\*\        - SYSCLK_SRC_HSI40M 
*\*\parm  freq(Hz):
*\*\        - 48000000 
*\*\        - 40000000
*\*\        - 24000000 
*\*\        - 8000000 
**/
void SetSysClock(uint8_t src, uint32_t freq)
{
    uint32_t status_value = 0, counter_value = 0;
    uint32_t sys_div = 0;
	
    
    /* Set Latency before switching the clock to prevent the chip flying  */
    FLASH_Latency_Set(FLASH_LATENCY_1);
    switch (freq)
    {
      case 8000000:
        if(src == SYSCLK_SRC_HSI40M)
        {
            sys_div = RCC_HSICLK_DIV5;
        }
        else
        {
            sys_div = RCC_HSICLK_DIV6;
        }
        break;
      case 24000000:
        sys_div = RCC_HSICLK_DIV2;
        break;
      case 40000000:
        sys_div = RCC_HSICLK_DIV1;
        break;
      case 48000000:
        sys_div = RCC_HSICLK_DIV1;
        break;
      default:
        while(1);
       
    }	
        
    /* HCLK = SYSCLK */
    RCC_Hclk_Config(RCC_SYSCLK_DIV1);
    /* PCLK = HCLK */
    RCC_Pclk_Config(RCC_HCLK_DIV1);

    if(src == SYSCLK_SRC_HSI48M)
	{

        /* Select HSI 48M*/
        PWR->CTRL3 &= ~PWR_CTRL3_HSISEL;	//48M

        /* Wait till HSI is ready and if Time out is reached exit */
        do
        {
                status_value = RCC->HSICTRL & RCC_HSICTRL_HSI48MRDF;
                counter_value++;
        } while ((status_value == 0) && (counter_value != HSI_STARTUP_TIMEOUT));

        if(status_value == RCC_HSICTRL_HSI48MRDF)
        {
             RCC_Sysclk_Config(sys_div);
        }
        else
        {
            while(1);
        }
    
	}
    else if(src == SYSCLK_SRC_HSI40M)
	{
        /* Select HSI 40M */
        PWR->CTRL3 |= PWR_CTRL3_HSISEL; //40M

        /* Wait till HSI is ready and if Time out is reached exit */
        do
        {
                status_value = RCC->HSICTRL & RCC_HSICTRL_HSI40MRDF;
                counter_value++;
        } while ((status_value == 0) && (counter_value != HSI_STARTUP_TIMEOUT));

        if(status_value == RCC_HSICTRL_HSI40MRDF)
        {
             RCC_Sysclk_Config(sys_div);
                            
        }
        else
        {
            while(1);
        }
	 }
	 else
	 {
		 while(1);
	 }
     
     /* Flash wait state 0: SYSCLK <= 24M 1: SYSCLK <= 48M */
    if(freq <= SYSCLK_FREQ_24M)
    {
        /*8M\24M */
        FLASH_Latency_Set(FLASH_LATENCY_0);
    }
    else
    {
        /*40M\48M */
        FLASH_Latency_Set(FLASH_LATENCY_1);
    }
}
void CLK_Init(void)
{
	SetSysClock(SYSCLK_SRC_HSI48M,24000000);
}
void SysTickInit(void)
{
	/* Get SystemCoreClock */
    System_Core_Clock_Frequency_Update();

    /* Config 10ms SysTick  */
    SysTick_Config(SystemCoreClockFrequency/SYSTICK_1MS);
}
void PwmInit(TIM_Module* TIMx)
{
	TIM_TimeBaseInitType TIM_TimeBaseStructure;
	OCInitType TIM_OCInitStructure;
	uint16_t TimerPeriod   = 0;
	uint16_t Channel3Pulse = 0;
    /* TIMx Configuration 
    Generate PWM signals with different duty cycles:
    TIM1CLK = SystemCoreClockFrequency, Prescaler = 0, TIM1 counter clock = SystemCoreClockFrequency

    The objective is to generate 7 PWM signal at 17.57 KHz:
     - TIMx_Period = (SystemCoreClockFrequency / 17570) - 1
    The Timer pulse is calculated as follows:
     - ChannelxPulse = DutyCycle * (TIM1_Period - 1) / 100  */
	
    TimerPeriod = (SystemCoreClockFrequency / 35140 ) - 1;
    /* Compute CCDAT3 value to generate a duty cycle at 25%  for channel 3 and 3N */
//    Channel3Pulse = (uint16_t)(((uint32_t)25 * (TimerPeriod - 1)) / 100); 
	Channel3Pulse = 0; 

    /* Time Base configuration */
    TIM_Base_Struct_Initialize(&TIM_TimeBaseStructure);
    TIM_TimeBaseStructure.Prescaler = 0;
    TIM_TimeBaseStructure.CntMode   = TIM_CNT_MODE_UP;
    TIM_TimeBaseStructure.Period    = TimerPeriod;
    TIM_TimeBaseStructure.ClkDiv    = 0;
    TIM_TimeBaseStructure.RepetCnt  = 0;

    TIM_Base_Initialize(TIMx, &TIM_TimeBaseStructure);

    /* Channel 1,2,3,4 Configuration in PWM mode */
    TIM_Output_Channel_Struct_Initialize(&TIM_OCInitStructure);    
    TIM_OCInitStructure.OcMode       = TIM_OCMODE_PWM2;
    TIM_OCInitStructure.OutputState  = TIM_OUTPUT_STATE_ENABLE;
    TIM_OCInitStructure.OutputNState = TIM_OUTPUT_NSTATE_DISABLE;
    TIM_OCInitStructure.Pulse        = Channel3Pulse;
    TIM_OCInitStructure.OcPolarity   = TIM_OC_POLARITY_HIGH;//反向输出，平时为高电平    //TIM_OC_POLARITY_HIGH;	//比较输出极性为高
    TIM_OCInitStructure.OcNPolarity  = TIM_OCN_POLARITY_HIGH;
    TIM_OCInitStructure.OcIdleState  = TIM_OC_IDLE_STATE_SET;//   //TIM_OC_IDLE_STATE_SET;//空闲输出状态为低
    TIM_OCInitStructure.OcNIdleState = TIM_OCN_IDLE_STATE_RESET;
    TIM_Output_Channel3_Initialize(TIMx, &TIM_OCInitStructure);
	
	TIM_OCInitStructure.Pulse = Channel3Pulse;
    TIM_Output_Channel4_Initialize(TIMx, &TIM_OCInitStructure);
	
//	/* Channel 1,2,3,4 Configuration in PWM mode */
//    TIM_Output_Channel_Struct_Initialize(&TIM_OCInitStructure);    
//    TIM_OCInitStructure.OcMode       = TIM_OCMODE_PWM2;
//    TIM_OCInitStructure.OutputState  = TIM_OUTPUT_STATE_DISABLE;
//    TIM_OCInitStructure.OutputNState = TIM_OUTPUT_NSTATE_ENABLE;
//    TIM_OCInitStructure.Pulse        = Channel3Pulse;
//    TIM_OCInitStructure.OcPolarity   = TIM_OC_POLARITY_LOW;	//比较输出极性为高
//    TIM_OCInitStructure.OcNPolarity  = TIM_OCN_POLARITY_LOW;
//    TIM_OCInitStructure.OcIdleState  = TIM_OC_IDLE_STATE_RESET;//空闲输出状态为高
//    TIM_OCInitStructure.OcNIdleState = TIM_OCN_IDLE_STATE_RESET;
//    TIM_Output_Channel2_Initialize(TIMx, &TIM_OCInitStructure);

    /* TIM1 counter enable */
    TIM_On(TIMx);

    /* TIM1 Main Output Enable */
    TIM_PWM_Output_Enable(TIMx);
}

void Tim3Config(void)
{
	
	TIM_TimeBaseInitType TIM_TimeBaseStructure;
    TIM_Base_Struct_Initialize(&TIM_TimeBaseStructure);
    /* Time base configuration */
    TIM_TimeBaseStructure.Period    = 0xffff; // freq = 48MHz/480 = 100kHz
    TIM_TimeBaseStructure.Prescaler = 47;//47分频，计一次 2uS
    TIM_TimeBaseStructure.ClkDiv    = 0;
    TIM_TimeBaseStructure.CntMode   = TIM_CNT_MODE_UP;

    TIM_Base_Initialize(TIM3, &TIM_TimeBaseStructure);

    /* Prescaler configuration */
    TIM_Base_Reload_Mode_Set(TIM3, TIM_PSC_RELOAD_MODE_IMMEDIATE);

    /* TIM1 enable counter */
    TIM_On(TIM3);
}
ADC_InitType ADC_InitStructure;
void ADC_Initial(void)
{
	
    /* ADC configuration ------------------------------------------------------*/
    ADC_InitStructure.MultiChEn      = ENABLE;
    ADC_InitStructure.ContinueConvEn = DISABLE;//连续扫描
    ADC_InitStructure.ExtTrigSelect  = ADC_EXT_TRIGCONV_REGULAR_SWSTRRCH;
    ADC_InitStructure.DatAlign       = ADC_DAT_ALIGN_R;
    ADC_InitStructure.ChsNumber      = ADC_REGULAR_LEN_1;
    ADC_Initializes(&ADC_InitStructure);
	
	ADC_Regular_Sequence_Multi_Config(ADC_Channel_04_PA12,0);
	//ADC_Regular_Sequence_Multi_Config(ADC_Channel_02_PA5,1);

	/* Configure channel sample time ----------------------*/
	ADC_Channel_Sample_Time_Config(ADC_SAMP_TIME_12CYCLES);
	
	/* Enable ENDC interrupt */
    ADC_Interrupts_Enable(ADC_SET_INT_TYPE_OTHER, ADC_INT_ENDC);
	
	/* enable software  conversion-------------------------*/
	ADC_Regular_Channels_Software_Conversion_Operation(ADC_EXTRTRIG_SWSTRRCH_ENABLE);
	
    /* Enable ADC */
    ADC_ON();
	
    /* Check ADC Ready */
    while(ADC_Flag_Status_Get(ADC_RD_FLAG,ADC_FLAG_STR,ADC_FLAG_RDY) == RESET)
        ;
    while(ADC_Flag_Status_Get(ADC_RD_FLAG,ADC_FLAG_STR,ADC_FLAG_PD_RDY))
		;	
}
/*******************************************************************************
* @name   : InitIo
* @brief  : Init io
* @param  : void
* @retval : void
*******************************************************************************/
void InitIo(void)
{
	RCC_APB_Peripheral_Clock_Enable(RCC_APB_PERIPH_TIM1 |RCC_APB_PERIPH_IOPB| RCC_APB_PERIPH_IOPA| RCC_APB_PERIPH_AFIO);
    GPIO_InitType GPIO_InitStructure;
	/* Assign default value to GPIO_InitStructure structure */
	GPIO_Structure_Initialize(&GPIO_InitStructure);
	
	GPIO_InitStructure.Pin       = GPIO_PIN_5;
	GPIO_InitStructure.GPIO_Mode = GPIO_MODE_INPUT;
	GPIO_InitStructure.GPIO_Pull = GPIO_PULL_UP;
	/* Initialize GPIO */
	GPIO_Peripheral_Initialize(GPIOA, &GPIO_InitStructure);
	GPIO_Structure_Initialize(&GPIO_InitStructure);
	
	GPIO_InitStructure.Pin       = GPIO_PIN_4|GPIO_PIN_15;
	GPIO_InitStructure.GPIO_Mode = GPIO_MODE_INPUT;
	GPIO_InitStructure.GPIO_Pull = GPIO_NO_PULL;
	/* Initialize GPIO */
	GPIO_Peripheral_Initialize(GPIOA, &GPIO_InitStructure);
	
	GPIO_Structure_Initialize(&GPIO_InitStructure);
	GPIO_InitStructure.Pin          = GPIO_PIN_11;
	GPIO_InitStructure.GPIO_Pull    = GPIO_NO_PULL;
	GPIO_Peripheral_Initialize(GPIOA, &GPIO_InitStructure);
	
//	GPIO_Structure_Initialize(&GPIO_InitStructure);
//	GPIO_InitStructure.Pin            = GPIO_PIN_14;
//	GPIO_InitStructure.GPIO_Mode      = GPIO_MODE_AF_PP;
//	GPIO_InitStructure.GPIO_Alternate = GPIO_AF7_BEEPER;
//	GPIO_Peripheral_Initialize(GPIOA, &GPIO_InitStructure);
//	/* BEEPER Frequency Select, Clock source is LSI 32K */
//	BEEPER_Frequency_Select(BEEPER_FREQ_4KHZ);
//	BEEPER_Inverted_Disable();
//	BEEPER_Disable();
	
    GPIO_Structure_Initialize(&GPIO_InitStructure);
    /* Select the GPIO pin to control */
    GPIO_InitStructure.Pin          = GPIO_PIN_1|GPIO_PIN_3|GPIO_PIN_13;
    /* Set pin mode to general push-pull output */
    GPIO_InitStructure.GPIO_Mode    = GPIO_MODE_OUT_PP;
    /* Set the pin drive current to 4MA*/
    GPIO_InitStructure.GPIO_Current = GPIO_HIGH_DREIVE;
    /* Initialize GPIO */
    GPIO_Peripheral_Initialize(GPIOA, &GPIO_InitStructure);
	GPIO_Pins_Reset(GPIOA,GPIO_PIN_1);
	GPIO_Pins_Reset(GPIOA,GPIO_PIN_3);
	GPIO_Pins_Reset(GPIOA,GPIO_PIN_13);
	
	GPIO_InitStructure.Pin          = GPIO_PIN_0;
    /* Set pin mode to general push-pull output */
    GPIO_InitStructure.GPIO_Mode    = GPIO_MODE_OUT_PP;
    /* Set the pin drive current to 4MA*/
    GPIO_InitStructure.GPIO_Current = GPIO_HIGH_DREIVE;
    /* Initialize GPIO */
    GPIO_Peripheral_Initialize(GPIOB, &GPIO_InitStructure);
	
	GPIO_Pins_Reset(GPIOB,GPIO_PIN_0);
	//GPIO_Pins_Reset(GPIOB,GPIO_PIN_1);
	//GPIO_Pins_Reset(GPIOA,GPIO_PIN_7);
	
	GPIO_Structure_Initialize(&GPIO_InitStructure);
		/* GPIOA Configuration: Channel 1(TIM1) as alternate function push-pull */
    GPIO_InitStructure.Pin        = GPIO_PIN_10;
    GPIO_InitStructure.GPIO_Mode  = GPIO_MODE_AF_PP;
    GPIO_InitStructure.GPIO_Current = GPIO_LOW_DREIVE;
    GPIO_InitStructure.GPIO_Alternate = GPIO_AF2_TIM1;
    GPIO_Peripheral_Initialize(GPIOA, &GPIO_InitStructure);
	
//	  /* GPIOA Configuration: Channel 3(TIM1) as alternate function push-pull */
//	GPIO_InitStructure.Pin        = GPIO_PIN_13;
//    GPIO_InitStructure.GPIO_Alternate = GPIO_AF4_TIM1;
//    GPIO_Peripheral_Initialize(GPIOA, &GPIO_InitStructure);
	
	  /* GPIOA Configuration: Channel 3(TIM1) as alternate function push-pull */
	GPIO_InitStructure.Pin        = GPIO_PIN_6;
    GPIO_InitStructure.GPIO_Alternate = GPIO_AF3_TIM1;
    GPIO_Peripheral_Initialize(GPIOA, &GPIO_InitStructure);
	
	GPIO_Structure_Initialize(&GPIO_InitStructure);
    /* Configure PA2 as analog input -------------------------*/
    GPIO_InitStructure.Pin       = GPIO_PIN_12;
    GPIO_InitStructure.GPIO_Mode = GPIO_MODE_ANALOG;
    GPIO_Peripheral_Initialize(GPIOA, &GPIO_InitStructure);
}

int32_t main(void)
{
	CLK_Init();
	RCC_Configuration();
//	if(RCC_Flag_Status_Get(RCC_FLAG_IWDGRST) != RESET)//看门狗复位
//	{
//		beep_buf.beep_num_h = 15;      //蜂鸣周期1
//		beep_buf.beep_num_l = 15;      //蜂鸣周期1
//		beep_buf.beep_short = 4;	  //2短2长
//		beep_buf.beep_long  = 1;	  //
//	}else if(RCC_Flag_Status_Get(RCC_FLAG_PINRST) != RESET)//复位口复位
//	{
//		beep_buf.beep_num_h = 15;      //蜂鸣周期1
//		beep_buf.beep_num_l = 15;      //蜂鸣周期1
//		beep_buf.beep_short = 5;	  //2短2长
//		beep_buf.beep_long  = 1;	  //
//	}else if(RCC_Flag_Status_Get(RCC_FLAG_PORRST) != RESET)//IO口异常复位
//	{
//		beep_buf.beep_num_h = 15;      //蜂鸣周期1
//		beep_buf.beep_num_l = 15;      //蜂鸣周期1
//		beep_buf.beep_short = 6;	  //2短2长
//		beep_buf.beep_long  = 1;	  //
//	}else if(RCC_Flag_Status_Get(RCC_FLAG_SFTRST) != RESET)//软件复位
//	{
//		beep_buf.beep_num_h = 15;      //蜂鸣周期1
//		beep_buf.beep_num_l = 15;      //蜂鸣周期1
//		beep_buf.beep_short = 7;	  //2短2长
//		beep_buf.beep_long  = 1;	  //
//	}else if(RCC_Flag_Status_Get(RCC_FLAG_LVRRST) != RESET)//低电压复位
//	{
//		beep_buf.beep_num_h = 15;      //蜂鸣周期1
//		beep_buf.beep_num_l = 15;      //蜂鸣周期1
//		beep_buf.beep_short = 2;	  //2短2长
//		beep_buf.beep_long  = 1;	  //
//	}else if(RCC_Flag_Status_Get(RCC_FLAG_LPWRRST) != RESET)//低电压复位
//	{
//		beep_buf.beep_num_h = 15;      //蜂鸣周期1
//		beep_buf.beep_num_l = 15;      //蜂鸣周期1
//		beep_buf.beep_short = 3;	  //2短2长
//		beep_buf.beep_long  = 1;	  //
//	}
	beep_buf.beep_num_h = 1;      //蜂鸣周期1
	beep_buf.beep_num_l = 0;      //蜂鸣周期1
	beep_buf.beep_short = 3;	  //2短2长
	beep_buf.beep_long  = 2;	  //
	RCC_Reset_Flag_Clear();
	remote_data.addr_n.add_word =  (*(__IO uint32_t*)(ADDERS_FLASH ));
	moto_control_data.last_location[MOTO_N_1] = (*(__IO uint32_t*)(LOCATION_FLASH ));
	moto_control_data.location[MOTO_N_1] = moto_control_data.last_location[MOTO_N_1];
	if(moto_control_data.location[MOTO_N_1] > (MAX_LOCATION_C_DRV + MIN_LOCATION_C_DRV))
	{
		moto_control_data.location[MOTO_N_1] = moto_control_data.last_location[MOTO_N_1]=MAX_LOCATION_C_DRV;
	}
    PwmInit(TIM1);
	Tim3Config();
	DeviceInit();
    InitIo();
	ADC_Initial();
	NVIC_Configuration();
    SysTickInit();//必须发在ADC初始化后面，要不然会启动不了
	
	DelayMs(1000);
	//SWD_As_GPIO_Initialize();
	UartConfigInit(9600);
//	Uart2ConfigInit(9600);
	
	SpeedPidInit();
	HallDataInit();
    osStartWatchdog();
    osStartTimer(APP_ID,SOS_TASK_KEY_INTERVAL);
	osSetTaskEvent(SOS_TASK_ID_KEY, SOS_EVENT_KEY_PROCESS);
    osStartTimer(APP_ID,SOS_TASK_MOTO_INTERVAL);
	osSetTaskEvent(SOS_TASK_ID_MOTO, SOS_EVENT_MOTO_PROCESS);
	while (1)
	{
//		if(shut_ad_test)
//		{
//			shut_ad_test = 0;
//			if(shut_ad > 2785)//3.4V
//			{
//				if(pow_err < 5)
//				{
//					pow_err++;
//				}
//				if(pow_err == 3)//触发掉电报警
//				{
//					LED_OUT_DRV(0);
//					FAN_OUT_DRV_OFF();
//					STZN_OUT_DRV_OFF();
//					HEAT_OUT_DRV_OFF();
//					FLASH_Unlock();
//					/* Erase */
//					if (FLASH_EOP != FLASH_One_Page_Erase(LOCATION_FLASH))
//					{
//					}
//					if (FLASH_EOP != FLASH_Word_Program(LOCATION_FLASH, (uint32_t)moto_control_data.location[MOTO_N_1]))
//					{
//					}
//					FLASH_Lock();
//				}
//			}
//			else
//			{
//				pow_err = 0;
//			}
//		}
//        if(pow_err < 3)

		{
			if (RfInput(GPIOA->PID&GPIO_PIN_5,rf_receive) == SUCCESS){
				if(rf_receive[4] == CMD_PAIRING)//配对遥控器
				{
					if(pairing_time < PAIRING_TIME_MAX)
					{
						if((remote_data.addr_n.addrs[0] != rf_receive[0]) || (remote_data.addr_n.addrs[1] != rf_receive[1]) ||\
						   (remote_data.addr_n.addrs[2] != rf_receive[2]) || ((rf_receive[3]&0xf0) != (remote_data.addr_n.addrs[3]&0xf0)))//地址一致
						{
							remote_data.addr_n.addrs[0] = rf_receive[0];
							remote_data.addr_n.addrs[1] = rf_receive[1];
							remote_data.addr_n.addrs[2] = rf_receive[2];
							remote_data.addr_n.addrs[3] = rf_receive[3]&0xf0;
							remote_data.pairing_flg = 1;
						}
					}
				}
				else
				{
					if((remote_data.addr_n.addrs[0] == rf_receive[0]) && (remote_data.addr_n.addrs[1] == rf_receive[1]) &&\
					   (remote_data.addr_n.addrs[2] == rf_receive[2]) && (rf_receive[3] == (remote_data.addr_n.addrs[3]|CHANNEL_NUM)))//地址和通道一致
					{
						remote_data.rf_cmd = rf_receive[4];
						remote_data.new_cmd_flg = 1;
					}
				}
			}
			osProcessTasks();
		}
        HellNew();
	}
}

void SysTick_Handler(void)
{
	/* Enable ADC */
	ADC_ON();
	osTimerIsr();//任务调度基准
    cnt++;
}
volatile uint16_t current_buf[11];
volatile uint8_t  current_index = 0;
void ADC_IRQHandler(void)
{
    /* Get  */
	current_buf[current_index] = ADC_Regular_Group_Conversion_Data_Get(0);
	if(current_index >= 9)
	{
		current_index = 0;
		current_buf[10] = current_buf[0]+current_buf[1]+current_buf[2]+current_buf[3]+current_buf[4]+current_buf[5]+current_buf[6]+current_buf[7]+current_buf[8]+current_buf[9];
		current_buf[10] = current_buf[10]/10;
		moto_control_data.moto_ad[MOTO_N_1] = current_buf[10];
	}
	else
	{
		current_index++;
	}
	/* Clear ADC ENDC pending interrupt bit */
	ADC_INTFlag_Status_Clear(ADC_INT_FLAG_ENDC);
}
//void EXTI4_17_IRQHandler(void)
//{
//	if (RESET != EXTI_Interrupt_Status_Get(EXTI_LINE11))
//    {
//		if((GPIOA->PID&GPIO_PIN_11) == 0)//下降延
//		{
//			if((GPIOA->PID&GPIO_PIN_15) == 0)//A下降延的时候，B是低电平
//			{
//				if(moto_control_data.location[MOTO_N_1] < 0xffff)
//				{
//					moto_control_data.location[MOTO_N_1]++;
//				}
//			}
//			else
//			{
//				if(moto_control_data.location[MOTO_N_1] > 1)
//				{
//					moto_control_data.location[MOTO_N_1]--;
//				}
//			}
//		}
//		else
//		{
//			if((GPIOA->PID&GPIO_PIN_15) == 0)//A下降延的时候，B是低电平
//			{
//				if(moto_control_data.location[MOTO_N_1] > 1)
//				{
//					moto_control_data.location[MOTO_N_1]--;
//				}
//			}
//			else
//			{
//				if(moto_control_data.location[MOTO_N_1] < 0xffff)
//				{
//					moto_control_data.location[MOTO_N_1]++;
//				}
//			}
//		}
//        EXTI_Interrupt_Status_Clear(EXTI_LINE11);
//    }
//}



