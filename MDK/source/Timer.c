#include "Timer.h"
//Timer4 Config
void App_Timer4Cfg(uint16_t period)
{
    stc_tmr4_init_t stcTmr4Init;

    /* Enable TMR4_1 peripheral clock */
    FCG_Fcg2PeriphClockCmd(FCG2_PERIPH_TMR4_1, ENABLE);

    /************************* Configure TMR4_1 counter *************************/
    stcTmr4Init.u16ClockSrc = TMR4_CLK_SRC_INTERNCLK;
    stcTmr4Init.u16ClockDiv = TMR4_CLK_DIV32;
    stcTmr4Init.u16CountMode = TMR4_MD_SAWTOOTH;
    stcTmr4Init.u16PeriodValue = (uint16_t)(312*period);
    (void)TMR4_Init(CM_TMR4_1, &stcTmr4Init);
	TMR4_Start(CM_TMR4_1);
}
