#include "gpio.h"
#include "uart.h"

/* Counters and test variables for demo purposes */
volatile uint32_t loopCounter = 0;
volatile uint32_t testVariable1 = 0x12345678;
volatile uint32_t testVariable2 = 0xDEADBEEF;

/* Simple test loop to increment variables and show activity over UART */
void testLoop(void)
{
    loopCounter++;
    testVariable1 += 0x00000001;
    testVariable2 += 0x00000001;

    /* Print a dot periodically to show the system is running */
    if ((loopCounter % 100000) == 0)
    {
        uartSendChar('.');
    }
}

int main(void)
{
    /* Initialize GPIO and UART peripherals */
    gpioInit();
    uartInit();

    /* Print startup banner */
    uartSendString("\r\n");
    uartSendString("===================================\r\n");
    uartSendString("   STM32F446RE Mini-Debugger       \r\n");
    uartSendString("===================================\r\n");
    uartSendString("Firmware running...                \r\n");
    uartSendString("Send 'D' to halt and dump registers\r\n");
    uartSendString("Send 'R' to resume execution       \r\n");
    uartSendString("===================================\r\n");

    /* Main loop */
    while (1)
    {
        testLoop(); /* Perform demo activity */
    }

    return 0;
}