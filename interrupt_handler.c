#include "debugger.h"
#include "stm32f446re.h"

/* USART2 interrupt handler */
void USART2_IRQHandler(void)
{
    /* Check if a new byte has been received */
    if (USART2->SR & USART_SR_RXNE)
    {
        uint8_t rxCharInterrupt = USART2->DR & 0xFFU;

        /* If received character is 'D', enter debugger */
        if (rxCharInterrupt == 'D')
        {
            debuggerHaltResume();
        }
    }
}