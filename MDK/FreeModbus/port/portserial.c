/*
 * FreeModbus Libary: BARE Port
 * Copyright (C) 2006 Christian Walter <wolti@sil.at>
 *
 * This library is free software; you can redistribute it and/or
 * modify it under the terms of the GNU Lesser General Public
 * License as published by the Free Software Foundation; either
 * version 2.1 of the License, or (at your option) any later version.
 *
 * This library is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 * Lesser General Public License for more details.
 *
 * You should have received a copy of the GNU Lesser General Public
 * License along with this library; if not, write to the Free Software
 * Foundation, Inc., 51 Franklin St, Fifth Floor, Boston, MA  02110-1301  USA
 *
 * File: $Id$
 */

#include "port.h"
#include "USART.h"
#include "NVIC.h"
/* ----------------------- Modbus includes ----------------------------------*/
#include "mb.h"
#include "mbport.h"
#include "hc32_ll.h"        // Device header

int flag=0;
/* ----------------------- static functions ---------------------------------*/
static void prvvUARTTxReadyISR( void );
static void prvvUARTRxISR( void );

/* ----------------------- Start implementation -----------------------------*/
void
vMBPortSerialEnable( BOOL xRxEnable, BOOL xTxEnable )
{
    /* If xRXEnable enable serial receive interrupts. If xTxENable enable
     * transmitter empty interrupts.
     */
	if(xRxEnable == TRUE)
	{
		while(RESET == USART_GetStatus(CM_USART4,USART_FLAG_TX_CPLT)){};
		//UART中断使能
		_485_RX_EN();
		USART_FuncCmd(CM_USART4,USART_RX|USART_INT_RX,ENABLE);
	}
	else 
	{
		while(SET == USART_GetStatus(CM_USART2,USART_FLAG_RX_FULL)){};
	  //禁止接收和接收中断
		USART_FuncCmd(CM_USART4,USART_RX|USART_INT_RX,DISABLE);
	}
  //串口发送中断使能
	if(xTxEnable == TRUE)
	{
	  //使能发送中断
		_485_TX_EN();
		USART_FuncCmd(CM_USART4,USART_TX|USART_INT_TX_EMPTY,ENABLE);
	}
	else
	{
    //禁止发送中断
		while(RESET == USART_GetStatus(CM_USART4,USART_FLAG_TX_CPLT)){};
		USART_FuncCmd(CM_USART4,USART_TX|USART_INT_TX_EMPTY,DISABLE);
	}

}

BOOL
xMBPortSerialInit( UCHAR ucPORT, ULONG ulBaudRate, UCHAR ucDataBits, eMBParity eParity )
{
	App_USARTxCfg((uint32_t)ulBaudRate);
	USART_NVIC();
    return TRUE;
}

BOOL
xMBPortSerialPutByte( CHAR ucByte )
{
    /* Put a byte in the UARTs transmit buffer. This function is called
     * by the protocol stack if pxMBFrameCBTransmitterEmpty( ) has been
     * called. */
	USART_WriteData(CM_USART4,ucByte);
    return TRUE;
}

BOOL
xMBPortSerialGetByte( CHAR * pucByte )
{
    /* Return the byte in the UARTs receive buffer. This function is called
     * by the protocol stack after pxMBFrameCBByteReceived( ) has been called.
     */
	while(USART_GetStatus(CM_USART4, USART_FLAG_RX_FULL) == RESET);
	*pucByte = USART_ReadData(CM_USART4);

    return TRUE;
}

/* Create an interrupt handler for the transmit buffer empty interrupt
 * (or an equivalent) for your target processor. This function should then
 * call pxMBFrameCBTransmitterEmpty( ) which tells the protocol stack that
 * a new character can be sent. The protocol stack will then call 
 * xMBPortSerialPutByte( ) to send the character.
 */
static void prvvUARTTxReadyISR( void )
{
    pxMBFrameCBTransmitterEmpty(  );
}

/* Create an interrupt handler for the receive interrupt for your target
 * processor. This function should then call pxMBFrameCBByteReceived( ). The
 * protocol stack will then call xMBPortSerialGetByte( ) to retrieve the
 * character.
 */
static void prvvUARTRxISR( void )
{
    pxMBFrameCBByteReceived(  );
}
/**
  * @brief  This function handles usart1 Handler.
  * @param  None
  * @retval None
  */
//串口中断函数

/* INT_SRC_USART4_RI Callback. */
void INT_SRC_USART4_RI_IrqCallback(void)
{	//发生接收中断
	if(USART_GetStatus(CM_USART4, USART_FLAG_RX_FULL) == SET){
		prvvUARTRxISR(); //串口接收中断调用函数
		USART_ClearStatus(CM_USART4,USART_FLAG_RX_FULL);
	}
    //add your codes here
}
/* INT_SRC_USART4_TCI Callback. */
void INT_SRC_USART4_TI_IrqCallback(void)
{
    //add your codes here
	if(USART_GetStatus(CM_USART4, USART_FLAG_TX_EMPTY) == SET){
		prvvUARTTxReadyISR(); //串口发送中断调用函数
		USART_ClearStatus(CM_USART4,USART_FLAG_TX_EMPTY);
	}
}