#include "uart_cfg.h"
#include "app_timer.h"
volatile uint8_t rx_len1=0;
volatile DRV_UART_INSTANT_TypeDef vUART1INSTANT, *pUART1INSTANT;
volatile UART_Process_TypeDef vUART1TxProcess;
volatile UART_Process_TypeDef vUART1RxProcess;
void UART1_TxProcessStructInit(void)
{
	vUART1TxProcess.type     = emType_IT;		//中断
	vUART1TxProcess.sync     = emType_ASync;	//异步
	vUART1TxProcess.block    = false;			//阻塞
	vUART1TxProcess.Process  = false;			//处理标记
	vUART1TxProcess.Complete   = false;			//完成标记
	vUART1TxProcess.Ptr      = NULL;
	vUART1TxProcess.Cnt      = 0;
}

void UART1_RxProcessStructInit(void)
{
	vUART1RxProcess.type     = emType_IT;
	vUART1RxProcess.sync     = emType_ASync;
	vUART1RxProcess.block    = false;
	vUART1RxProcess.Process  = false;
	vUART1RxProcess.Complete   = false;
	vUART1RxProcess.Ptr      = NULL;
	vUART1RxProcess.Cnt      = 0;
}


/*******************************************************************************
* @name   : UART1_WriteBuf
* @brief  : Send the data
* @param  : None
* @retval :
*******************************************************************************/
void UART1_WriteBuf(uint8_t* ptr, uint16_t count)
{
	vUART1TxProcess.Ptr = ptr;
	vUART1TxProcess.Cnt = count;
	vUART1TxProcess.Cnt--;
	UART_Interrupt_Status_Clear(UART1,UART_INT_TXC);        //清中断状态位
    UART_Data_Send(UART1, *(uint8_t*)(vUART1TxProcess.Ptr++)); //启动UART1发送第一个字节
}
volatile uint8_t vtemp[50];
volatile uint8_t receive_flg = 0;
volatile uint8_t rx_index = 0;
void UART1_IRQHandler(void)
{
	// Receive packet
	if(UART_Interrupt_Status_Get(UART1, UART_INT_RXDNE) != RESET){         //UART1数据接收
		//UART_Interrupt_Status_Clear(UART1,UART_INT_RXDNE);        //清中断状态位
        if(rx_index >= 49)
        {
            rx_index = 0;
        }
		osStartTimer(TIMEING,SOS_UART1_END_TIMING);
		vtemp[rx_index++] = UART_Data_Receive(UART1);   //接收数据字节	
	}
  	if(UART_Interrupt_Status_Get(UART1, UART_INT_TXC) != RESET){         //UART1数据发送                                            
        UART_Interrupt_Status_Clear(UART1,UART_INT_TXC);        //清中断状态位
        if (vUART1TxProcess.Cnt > 0) {
            UART_Data_Send(UART1, *(uint8_t*)(vUART1TxProcess.Ptr));
            vUART1TxProcess.Ptr++;
            vUART1TxProcess.Cnt--;
        }
        else
        {
            vUART1TxProcess.Cnt = 0;
        }
    }
}

/*******************************************************************************
* @name   : Uart_ConfigInit
* @brief  : Uart Config Init
* @param  : uint32_t bound
* @retval : void
*******************************************************************************/
void UartConfigInit(uint32_t bound)
{
	UART_InitType UART_InitStructure;
	RCC_APB_Peripheral_Clock_Enable(RCC_APB_PERIPH_IOPA | RCC_APB_PERIPH_IOPB|RCC_APB_PERIPH_UART1);
	
	NVIC_InitType NVIC_InitStructure;

    /* Enable the UARTy Interrupt */
    NVIC_InitStructure.NVIC_IRQChannel         = UART1_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelPriority = NVIC_PRIORITY_1;
    NVIC_InitStructure.NVIC_IRQChannelCmd      = ENABLE;
    NVIC_Initializes(&NVIC_InitStructure);
	
	GPIO_InitType GPIO_InitStructure;

    /* Initialize GPIO_InitStructure */
    GPIO_Structure_Initialize(&GPIO_InitStructure);
   
    /* Configure UARTy Tx as alternate function push-pull */
    GPIO_InitStructure.Pin            = GPIO_PIN_2;    
    GPIO_InitStructure.GPIO_Mode      = GPIO_MODE_AF_PP;
    GPIO_InitStructure.GPIO_Alternate = GPIO_AF5_UART1;
    GPIO_Peripheral_Initialize(GPIOA, &GPIO_InitStructure);

    /* Configure UARTx Rx as alternate function push-pull */
    GPIO_InitStructure.Pin            = GPIO_PIN_1;
    GPIO_InitStructure.GPIO_Mode      = GPIO_MODE_INPUT;
    GPIO_InitStructure.GPIO_Alternate = GPIO_AF2_UART1;
    GPIO_Peripheral_Initialize(GPIOB, &GPIO_InitStructure);    

/* UARTy and UARTz configuration */
    UART_InitStructure.BaudRate   = bound;
    UART_InitStructure.WordLength = UART_WL_8B;
    UART_InitStructure.StopBits   = UART_STPB_1;
    UART_InitStructure.Parity     = UART_PE_NO;
    UART_InitStructure.Mode       = UART_MODE_RX | UART_MODE_TX;

    /* Configure UARTy and UARTz */
    UART_Initializes(UART1, &UART_InitStructure);

    /* Enable UARTy Receive and Transmit interrupts */
    UART_Interrput_Enable(UART1, UART_INT_RXDNE);
    UART_Interrput_Enable(UART1, UART_INT_TXC);


    /* Enable the UARTy and UARTz */
    UART_Enable(UART1);
}

/*******************************************************************************
* @name   : UartSendByte
* @brief  : Uart Send Byte
* @param  : uint8_t dat
* @retval : void
*******************************************************************************/
void UartSendByte(uint8_t dat)
{
    UART1_WriteBuf(&dat, (uint32_t)1);
}

/*******************************************************************************
* @name   : UartSendGroup
* @brief  : Uart Send Group
* @param  : uint8_t* buf,uint16_t len
* @retval : void
*******************************************************************************/
void UartSendGroup(uint8_t* buf, uint16_t len)
{
	UART1_WriteBuf(buf, (uint32_t)len);
}
//*******UART2****************************************************************
volatile uint8_t rx_len2=0;
volatile DRV_UART_INSTANT_TypeDef vUART2INSTANT, *pUART2INSTANT;
volatile UART_Process_TypeDef vUART2TxProcess;
volatile UART_Process_TypeDef vUART2RxProcess;
void UART2_TxProcessStructInit(void)
{
	vUART2TxProcess.type     = emType_IT;		//中断
	vUART2TxProcess.sync     = emType_ASync;	//异步
	vUART2TxProcess.block    = false;			//阻塞
	vUART2TxProcess.Process  = false;			//处理标记
	vUART2TxProcess.Complete   = false;			//完成标记
	vUART2TxProcess.Ptr      = NULL;
	vUART2TxProcess.Cnt      = 0;
}

void UART2_RxProcessStructInit(void)
{
	vUART2RxProcess.type     = emType_IT;
	vUART2RxProcess.sync     = emType_ASync;
	vUART2RxProcess.block    = false;
	vUART2RxProcess.Process  = false;
	vUART2RxProcess.Complete   = false;
	vUART2RxProcess.Ptr      = NULL;
	vUART2RxProcess.Cnt      = 0;
}


/*******************************************************************************
* @name   : UART0_WriteBuf
* @brief  : Send the data
* @param  : None
* @retval :
*******************************************************************************/
void UART2_WriteBuf(uint8_t* ptr, uint16_t count)
{
	vUART2TxProcess.Ptr = ptr;
	vUART2TxProcess.Cnt = count;
	vUART2TxProcess.Cnt--;
    UART_Interrupt_Status_Clear(UART2, UART_INT_TXC);        //清中断状态位
    UART_Data_Send(UART2, *(uint8_t*)(vUART2TxProcess.Ptr++)); //启动UART2发送第一个字节
}
volatile uint8_t vtemp2[100];
volatile uint8_t receive2_flg = 0;
volatile uint8_t rx2_index = 0;
void UART2_IRQHandler(void)
{
// Receive packet
	if(UART_Interrupt_Status_Get(UART2, UART_INT_RXDNE) != RESET){         //UART1数据接收
		//UART_Interrupt_Status_Clear(UART2,UART_INT_RXDNE);        //清中断状态位
		vtemp2[rx2_index++] = UART_Data_Receive(UART2);   //接收数据字节	
        if(rx2_index >= 100)
        {
            rx2_index = 0;
        }
		osStartTimer(TIMEING,SOS_UART2_END_TIMING);
		
	}
  	if(UART_Interrupt_Status_Get(UART2, UART_INT_TXC) != RESET){         //UART1数据发送                                            
        UART_Interrupt_Status_Clear(UART2,UART_INT_TXC);        //清中断状态位
        if (vUART2TxProcess.Cnt > 0) {
            UART_Data_Send(UART2, *(uint8_t*)(vUART2TxProcess.Ptr));
            vUART2TxProcess.Ptr++;
            vUART2TxProcess.Cnt--;
        }
        else
        {
            vUART2TxProcess.Cnt = 0;
        }
    }
}
/*******************************************************************************
* @name   : Uart_ConfigInit
* @brief  : Uart Config Init
* @param  : uint32_t bound
* @retval : void
*******************************************************************************/
void Uart2ConfigInit(uint32_t bound)
{      
	UART_InitType UART_InitStructure;
	RCC_APB_Peripheral_Clock_Enable(RCC_APB_PERIPH_IOPA |RCC_APB_PERIPH_UART2);
	
	NVIC_InitType NVIC_InitStructure;

    /* Enable the UARTy Interrupt */
    NVIC_InitStructure.NVIC_IRQChannel         = UART2_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelPriority = NVIC_PRIORITY_2;
    NVIC_InitStructure.NVIC_IRQChannelCmd      = ENABLE;
    NVIC_Initializes(&NVIC_InitStructure);
	
	GPIO_InitType GPIO_InitStructure;

    /* Initialize GPIO_InitStructure */
    GPIO_Structure_Initialize(&GPIO_InitStructure);
   
    /* Configure UARTy Tx as alternate function push-pull */
    GPIO_InitStructure.Pin            = GPIO_PIN_8;    
    GPIO_InitStructure.GPIO_Mode      = GPIO_MODE_AF_PP;
    GPIO_InitStructure.GPIO_Alternate = GPIO_AF1_UART2;
    GPIO_Peripheral_Initialize(GPIOA, &GPIO_InitStructure);

    /* Configure UARTx Rx as alternate function push-pull */
    GPIO_InitStructure.Pin            = GPIO_PIN_7;
    GPIO_InitStructure.GPIO_Mode      = GPIO_MODE_INPUT;
    GPIO_InitStructure.GPIO_Alternate = GPIO_AF6_UART2;
    GPIO_Peripheral_Initialize(GPIOA, &GPIO_InitStructure);    

/* UARTy and UARTz configuration */
    UART_InitStructure.BaudRate   = bound;
    UART_InitStructure.WordLength = UART_WL_8B;
    UART_InitStructure.StopBits   = UART_STPB_1;
    UART_InitStructure.Parity     = UART_PE_NO;
    UART_InitStructure.Mode       = UART_MODE_RX | UART_MODE_TX;

    /* Configure UARTy and UARTz */
    UART_Initializes(UART2, &UART_InitStructure);

    /* Enable UARTy Receive and Transmit interrupts */
    UART_Interrput_Enable(UART2, UART_INT_RXDNE);
    UART_Interrput_Enable(UART2, UART_INT_TXC);


    /* Enable the UARTy and UARTz */
    UART_Enable(UART2);
}

/*******************************************************************************
* @name   : UartSendByte
* @brief  : Uart Send Byte
* @param  : uint8_t dat
* @retval : void
*******************************************************************************/
void Uart2SendByte(uint8_t dat)
{
    UART2_WriteBuf(&dat, (uint32_t)1);
}

/*******************************************************************************
* @name   : UartSendGroup
* @brief  : Uart Send Group
* @param  : uint8_t* buf,uint16_t len
* @retval : void
*******************************************************************************/
void Uart2SendGroup(uint8_t* buf, uint16_t len)
{
    UART2_WriteBuf(buf, (uint32_t)len);
}

