#include "GPIO.h"
#include "hc32_ll.h"
//Port Config
void App_PortCfg(void)
{
    /* GPIO initialize */
    stc_gpio_init_t stcGpioInit;
    /* PD2 set to GPIO-Output */
    (void)GPIO_StructInit(&stcGpioInit);
    stcGpioInit.u16PinDir = PIN_DIR_OUT;
    stcGpioInit.u16PinAttr = PIN_ATTR_DIGITAL;
    (void)GPIO_Init(GPIO_PORT_D, GPIO_PIN_02, &stcGpioInit);

    GPIO_SetFunc(GPIO_PORT_B,GPIO_PIN_13,GPIO_FUNC_37);//USART4-RX
    
    GPIO_SetFunc(GPIO_PORT_B,GPIO_PIN_14,GPIO_FUNC_36);//USART4-TX
    
}