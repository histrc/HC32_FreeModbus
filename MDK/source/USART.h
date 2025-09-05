#ifndef _USART_H
#define _USART_H
#include "hc32_ll.h"
#include <stdio.h>
#define _485_RE_GPIO_PORT					GPIO_PORT_D
#define _485_RE_PIN							GPIO_PIN_02
/// 不精确的延时
static void _485_delay(__IO uint32_t nCount)
{
	for(; nCount != 0; nCount--);
} 
/*控制收发引脚*/
//进入接收模式,必须要有延时等待485处理完数据
#define _485_RX_EN()			_485_delay(1000);GPIO_ResetPins(_485_RE_GPIO_PORT,_485_RE_PIN);  _485_delay(1000);
//进入发送模式,必须要有延时等待485处理完数据
#define _485_TX_EN()			_485_delay(1000);GPIO_SetPins(_485_RE_GPIO_PORT,_485_RE_PIN);  _485_delay(1000);

void App_USARTxCfg(uint32_t BaudRate);
void _485_SendByte( uint8_t ch);
#endif