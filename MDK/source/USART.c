#include "USART.h"
#include "hc32_ll.h"
#define SENDBUFF_SIZE   5000
uint8_t SendBuff[SENDBUFF_SIZE];
//USARTx Config
void App_USARTxCfg(uint32_t BaudRate)
{
    stc_usart_uart_init_t stcUartInit;

    /* Enable USART4 clock */
    FCG_Fcg1PeriphClockCmd(FCG1_PERIPH_USART4, ENABLE);
    /************************* Configure USART4***************************/
    USART_DeInit(CM_USART4);
    (void)USART_UART_StructInit(&stcUartInit);
    stcUartInit.u32ClockSrc = USART_CLK_SRC_INTERNCLK;
    stcUartInit.u32ClockDiv = USART_CLK_DIV16;
    stcUartInit.u32CKOutput = USART_CK_OUTPUT_DISABLE;
    stcUartInit.u32Baudrate = BaudRate;
    stcUartInit.u32DataWidth = USART_DATA_WIDTH_8BIT;
    stcUartInit.u32StopBit = USART_STOPBIT_1BIT;
    stcUartInit.u32Parity = USART_PARITY_NONE;
    stcUartInit.u32OverSampleBit = USART_OVER_SAMPLE_16BIT;
    stcUartInit.u32FirstBit = USART_FIRST_BIT_LSB;
    stcUartInit.u32StartBitPolarity = USART_START_BIT_FALLING;
    stcUartInit.u32HWFlowControl = USART_HW_FLOWCTRL_RTS;
    USART_UART_Init(CM_USART4, &stcUartInit, NULL);
    /* Enable USART_TX | USART_RX | USART_INT_TX_CPLT | USART_INT_RX function */
    USART_FuncCmd(CM_USART4, (USART_TX | USART_RX), ENABLE);
}
void _485_SendByte(  uint8_t ch )
{
	_485_TX_EN();
	/* 发送一个字节数据到USART4 */
	USART_WriteData(CM_USART4,ch);
	/* 等待发送完毕 */
	while (USART_GetStatus(CM_USART4, USART_FLAG_TX_CPLT) ==RESET);	
	_485_RX_EN()	;
}
/// 重定向c库函数printf到USART1
int fputc(int ch, FILE *f)
{		_485_TX_EN();
		/* 发送一个字节数据到USART1 */
		USART_WriteData(CM_USART4, (uint8_t) ch);
		
		/* 等待发送完毕 */
		while (USART_GetStatus(CM_USART4, USART_FLAG_TX_CPLT) ==RESET);		
	
		return (ch);
}

/// 重定向c库函数scanf到USART1
int fgetc(FILE *f)
{		_485_RX_EN();
		/* 等待串口1输入数据 */
		while (USART_GetStatus(CM_USART4,USART_FLAG_RX_FULL) == RESET);

		return (int)USART_ReadData(CM_USART4);
}
