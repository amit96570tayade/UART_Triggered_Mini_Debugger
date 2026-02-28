#include "uart.h"

/* Initialize USART2 for basic TX/RX with interrupts */
void uartInit(void)
{
    /* Enable USART2 clock */
    RCC->APB1ENR |= RCC_APB1ENR_USART2EN;

    /* Set baud rate */
    uartSetBaudRate(SYSTEM_CLOCK, UART_BAUD_RATE);

    /* Enable receiver and transmitter */
    USART2->CR1 |= USART_CR1_RE;
    USART2->CR1 |= USART_CR1_TE;

    /* Enable RXNE interrupt (data received) */
    USART2->CR1 |= USART_CR1_RXNEIE;

    /* Enable USART2 peripheral */
    USART2->CR1 |= USART_CR1_UE;

    /* Enable USART2 interrupt in NVIC */
    NVIC->ISER[USART2_IRQn / 32] |= (1 << (USART2_IRQn % 32));

    /* Set priority to 0 (highest) */
    uint8_t priority_field = (USART2_IRQn % 4) * 8;
    NVIC->IPR[USART2_IRQn / 4] |= (0 << (priority_field + 4));
}

/* Compute USART BRR register value for a given peripheral clock and baud rate */
uint16_t computeBaudRate(uint32_t periphClk, uint32_t baudRate)
{
    return ((periphClk + (baudRate / 2U)) / baudRate);
}

/* Set USART2 baud rate */
void uartSetBaudRate(uint32_t periphClk, uint32_t baudRate)
{
    USART2->BRR = computeBaudRate(periphClk, baudRate);
}

/* Transmit a single character */
void uartSendChar(char c)
{
    /* Wait until transmit data register is empty */
    while (!(USART2->SR & USART_SR_TXE));
    USART2->DR = (uint8_t)c;
}

/* Transmit a null-terminated string */
void uartSendString(char *str)
{
    while (*str)
    {
        uartSendChar(*str++);
    }
}

/* Transmit a 32-bit value as hexadecimal string (8 chars) */
void uartSendHex32(uint32_t value)
{
    const char hex_chars[] = "0123456789ABCDEF";

    /* Print each nibble from MSB to LSB */
    for (uint32_t i = 7; i < 8; i--) /* i >= 0 is handled by uint wrap-around */
    {
        uint8_t nibble = (value >> (i * 4)) & 0xFU;
        uartSendChar(hex_chars[nibble]);
    }
}