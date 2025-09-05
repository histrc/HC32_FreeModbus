#include "hc32_ll.h"
#include "Timer.h"
#include "USART.h"
#include "NVIC.h"
#include "port.h"
//Int Config
void USART_NVIC(void)
{
    stc_irq_signin_config_t stcIrq;

    /* IRQ sign-in */
    stcIrq.enIntSrc = INT_SRC_USART4_RI;
    stcIrq.enIRQn = INT086_IRQn;
    stcIrq.pfnCallback = &INT_SRC_USART4_RI_IrqCallback;
    (void)INTC_IrqSignIn(&stcIrq);
    /* NVIC config */
    NVIC_ClearPendingIRQ(INT086_IRQn);
    NVIC_SetPriority(INT086_IRQn, DDL_IRQ_PRIO_15);
    NVIC_EnableIRQ(INT086_IRQn);

    /* IRQ sign-in */
    stcIrq.enIntSrc = INT_SRC_USART4_TI;
    stcIrq.enIRQn = INT087_IRQn;
    stcIrq.pfnCallback = &INT_SRC_USART4_TI_IrqCallback;
    (void)INTC_IrqSignIn(&stcIrq);
    /* NVIC config */
    NVIC_ClearPendingIRQ(INT087_IRQn);
    NVIC_SetPriority(INT087_IRQn, DDL_IRQ_PRIO_15);
    NVIC_EnableIRQ(INT087_IRQn);
}
void timer4_nvic(void){
	stc_irq_signin_config_t stcIrq;
	 /* IRQ sign-in */
    stcIrq.enIntSrc = INT_SRC_TMR4_1_OVF;
    stcIrq.enIRQn = INT092_IRQn;
    stcIrq.pfnCallback = &INT_SRC_TMR4_1_OVF_IrqCallback;
    (void)INTC_IrqSignIn(&stcIrq);
    /* NVIC config */
    NVIC_ClearPendingIRQ(INT092_IRQn);
    NVIC_SetPriority(INT092_IRQn, DDL_IRQ_PRIO_15);
    NVIC_EnableIRQ(INT092_IRQn);
}