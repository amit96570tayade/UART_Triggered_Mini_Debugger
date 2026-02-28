#include "uart.h"
#include "debugger.h"
#include "common.h"

/* Holds a snapshot of CPU registers for debugging */
volatile cpuRegisters gCpuRegisters = {0};

/* Capture current CPU register state into gCpuRegisters */
void debuggerCaptureState(void)
{
    /* Save general-purpose registers R0–R12 */
    asm volatile(
        "str r0, [%0, #0]\n\t"
        "str r1, [%0, #4]\n\t"
        "str r2, [%0, #8]\n\t"
        "str r3, [%0, #12]\n\t"
        "str r4, [%0, #16]\n\t"
        "str r5, [%0, #20]\n\t"
        "str r6, [%0, #24]\n\t"
        "str r7, [%0, #28]\n\t"
        "str r8, [%0, #32]\n\t"
        "str r9, [%0, #36]\n\t"
        "str r10, [%0, #40]\n\t"
        "str r11, [%0, #44]\n\t"
        "str r12, [%0, #48]\n\t"
        : : "r"(&gCpuRegisters.r[0]) : "memory");

    /* Save stack pointer, link register, and program counter */
    asm volatile(
        "str r13, [%0, #52]\n\t"
        "str r14, [%0, #56]\n\t"
        "mov r1, pc\n\t"
        "str r1, [%0, #60]\n\t"
        : : "r"(&gCpuRegisters.r[0]) : "r1", "memory");

    /* Save processor status and control registers */
    asm volatile(
        "mrs r0, psr\n\t"
        "str r0, [%0, #0]\n\t"
        "mrs r0, msp\n\t"
        "str r0, [%0, #4]\n\t"
        "mrs r0, psp\n\t"
        "str r0, [%0, #8]\n\t"
        "mrs r0, basepri\n\t"
        "str r0, [%0, #12]\n\t"
        "mrs r0, faultmask\n\t"
        "str r0, [%0, #16]\n\t"
        "mrs r0, primask\n\t"
        "str r0, [%0, #20]\n\t"
        "mrs r0, control\n\t"
        "str r0, [%0, #24]\n\t"
        : : "r"(&gCpuRegisters.psr) : "r0", "memory");
}

/* Send captured CPU register state over UART */
void debuggerTransmitState(void)
{
    uartSendString("\r\n\r\n");
    uartSendString("---- GENERAL PURPOSE REGISTERS ----\r\n");

    /* Print R0–R12 */
    for (uint32_t i = 0; i < 13; i++)
    {
        uartSendChar('R');
        if (i >= 10)
        {
            uartSendChar('1');
            uartSendChar('0' + (i - 10));
            uartSendChar(' ');
            uartSendChar(' ');
            uartSendChar(' ');
            uartSendChar(' ');
            uartSendChar(' ');
            uartSendChar(' ');
        }
        else
        {
            uartSendChar('0' + i);
            uartSendChar(' ');
            uartSendChar(' ');
            uartSendChar(' ');
            uartSendChar(' ');
            uartSendChar(' ');
            uartSendChar(' ');
            uartSendChar(' ');
        }
        uartSendString(":       0x");
        uartSendHex32(gCpuRegisters.r[i]);
        uartSendString("\r\n");
    }

    /* Print special registers */
    uartSendString("SP       :       0x");
    uartSendHex32(gCpuRegisters.r[13]);
    uartSendString("\r\n");

    uartSendString("LR       :       0x");
    uartSendHex32(gCpuRegisters.r[14]);
    uartSendString("\r\n");

    uartSendString("PC       :       0x");
    uartSendHex32(gCpuRegisters.r[15]);
    uartSendString("\r\n");

    uartSendString("PSR      :       0x");
    uartSendHex32(gCpuRegisters.psr);
    uartSendString("\r\n");

    uartSendString("MSP      :       0x");
    uartSendHex32(gCpuRegisters.msp);
    uartSendString("\r\n");

    uartSendString("PSP      :       0x");
    uartSendHex32(gCpuRegisters.psp);
    uartSendString("\r\n");

    uartSendString("BASEPRI  :       0x");
    uartSendHex32(gCpuRegisters.basepri);
    uartSendString("\r\n");

    uartSendString("FAULTMASK:       0x");
    uartSendHex32(gCpuRegisters.faultmask);
    uartSendString("\r\n");

    uartSendString("PRIMASK  :       0x");
    uartSendHex32(gCpuRegisters.primask);
    uartSendString("\r\n");

    uartSendString("CONTROL  :       0x");
    uartSendHex32(gCpuRegisters.control);
    uartSendString("\r\n");
}

/* Halt execution, dump CPU state, and wait for resume command */
void debuggerHaltResume(void)
{
    /* Stop normal execution and UART RX interrupts */
    DISABLE_INTERRUPTS();
    USART2->CR1 &= ~USART_CR1_RXNEIE;

    /* Capture and transmit current CPU state */
    debuggerCaptureState();
    debuggerTransmitState();

    /* Clear any pending UART data */
    volatile uint32_t dummy = USART2->DR;
    (void)dummy;

    /* Wait until 'R' is received to resume execution */
    while (1)
    {
        if (USART2->SR & USART_SR_RXNE)
        {
            uint8_t rxCharPoll = USART2->DR & 0xFFU;
            if (rxCharPoll == 'R')
            {
                break;
            }
        }
    }

    /* Restore normal UART operation and interrupts */
    USART2->CR1 |= USART_CR1_RXNEIE;
    ENABLE_INTERRUPTS();
}