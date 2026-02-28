#ifndef UART_H
#define UART_H

#include <stdint.h>
#include "stm32f446re.h"

/* System clock and default baud rate for UART */
#define SYSTEM_CLOCK    16000000U   /* 16 MHz */
#define UART_BAUD_RATE  115200U     /* Default UART baud rate */

/* ======================== UART functions ======================== */

/* Initialize USART2 peripheral for TX, RX, and interrupts */
void uartInit(void);

/* Compute baud rate register value for a given peripheral clock */
uint16_t computeBaudRate(uint32_t periphClk, uint32_t baudRate);

/* Set USART2 baud rate */
void uartSetBaudRate(uint32_t periphClk, uint32_t baudRate);

/* Transmit a single character over UART */
void uartSendChar(char c);

/* Transmit a null-terminated string over UART */
void uartSendString(char *str);

/* Transmit a 32-bit value as 8-character hexadecimal string */
void uartSendHex32(uint32_t value);

#endif /* UART_H */