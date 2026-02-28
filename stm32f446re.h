#ifndef STM32F446RE_H
#define STM32F446RE_H

#include <stdint.h>

/* ======================== GPIO ======================== */
#define GPIOA_BASE 0x40020000U

typedef struct
{
    volatile uint32_t MODER;   /* GPIO port mode register */
    volatile uint32_t OTYPER;  /* GPIO port output type register */
    volatile uint32_t OSPEEDR; /* GPIO port output speed register */
    volatile uint32_t PUPDR;   /* GPIO port pull-up/pull-down register */
    volatile uint32_t IDR;     /* GPIO port input data register */
    volatile uint32_t ODR;     /* GPIO port output data register */
    volatile uint32_t BSRR;    /* GPIO port bit set/reset register */
    volatile uint32_t LCKR;    /* GPIO port configuration lock register */
    volatile uint32_t AFRL;    /* GPIO alternate function low register */
    volatile uint32_t AFRH;    /* GPIO alternate function high register */
} GPIO_TypeDef;

#define GPIOA ((GPIO_TypeDef *)GPIOA_BASE)

/* ======================== USART2 ======================== */
#define USART2_BASE 0x40004400U

typedef struct
{
    volatile uint32_t SR;   /* Status register */
    volatile uint32_t DR;   /* Data register */
    volatile uint32_t BRR;  /* Baud rate register */
    volatile uint32_t CR1;  /* Control register 1 */
    volatile uint32_t CR2;  /* Control register 2 */
    volatile uint32_t CR3;  /* Control register 3 */
    volatile uint32_t GTPR; /* Guard time and prescaler register */
} USART2_TypeDef;

#define USART2 ((USART2_TypeDef *)USART2_BASE)

/* USART2 status bits */
#define USART_SR_RXNE      (1 << 5)  /* Read data register not empty */
#define USART_SR_TXE       (1 << 7)  /* Transmit data register empty */

/* USART2 control bits */
#define USART_CR1_RE       (1 << 2)   /* Receiver enable */
#define USART_CR1_TE       (1 << 3)   /* Transmitter enable */
#define USART_CR1_RXNEIE   (1 << 5)   /* RXNE interrupt enable */
#define USART_CR1_UE       (1 << 13)  /* USART enable */

/* ======================== RCC ======================== */
#define RCC_BASE 0x40023800U

typedef struct
{
    volatile uint32_t CR;
    volatile uint32_t PLLCFGR;
    volatile uint32_t CFGR;
    volatile uint32_t CIR;
    volatile uint32_t AHB1RSTR;
    volatile uint32_t AHB2RSTR;
    volatile uint32_t AHB3RSTR;
    uint32_t RESERVED0;
    volatile uint32_t APB1RSTR;
    volatile uint32_t APB2RSTR;
    uint32_t RESERVED1[2];
    volatile uint32_t AHB1ENR;
    volatile uint32_t AHB2ENR;
    volatile uint32_t AHB3ENR;
    uint32_t RESERVED2;
    volatile uint32_t APB1ENR;
    volatile uint32_t APB2ENR;
    uint32_t RESERVED3[2];
    volatile uint32_t AHB1LPENR;
    volatile uint32_t AHB2LPENR;
    volatile uint32_t AHB3LPENR;
    uint32_t RESERVED4;
    volatile uint32_t APB1LPENR;
    volatile uint32_t APB2LPENR;
    uint32_t RESERVED5[2];
    volatile uint32_t BDCR;
    volatile uint32_t CSR;
    uint32_t RESERVED6[2];
    volatile uint32_t SSCGR;
    volatile uint32_t PLLI2SCFGR;
    volatile uint32_t PLLSAICFGR;
    volatile uint32_t DCKCFGR;
    volatile uint32_t CKGATENR;
    volatile uint32_t DCKCFGR2;
} RCC_TypeDef;

#define RCC ((RCC_TypeDef *)RCC_BASE)

/* RCC enable bits */
#define RCC_AHB1ENR_GPIOAEN     (1 << 0)   /* Enable clock for GPIOA */
#define RCC_APB1ENR_USART2EN    (1 << 17)  /* Enable clock for USART2 */

/* ======================== NVIC ======================== */
#define NVIC_BASE 0xE000E100U

typedef struct
{
    volatile uint32_t ISER[8];      /* Interrupt set-enable registers */
    uint32_t RESERVED0[24];
    volatile uint32_t ICER[8];      /* Interrupt clear-enable registers */
    uint32_t RESERVED1[24];
    volatile uint32_t ISPR[8];      /* Interrupt set-pending registers */
    uint32_t RESERVED2[24];
    volatile uint32_t ICPR[8];      /* Interrupt clear-pending registers */
    uint32_t RESERVED3[24];
    volatile uint32_t IABR[8];      /* Interrupt active bit registers */
    uint32_t RESERVED4[56];
    volatile uint8_t IPR[240];      /* Interrupt priority registers */
    uint32_t RESERVED5[644];
    volatile uint32_t STIR;         /* Software trigger interrupt register */
} NVIC_TypeDef;

#define NVIC ((NVIC_TypeDef *)NVIC_BASE)

/* IRQ number for USART2 */
#define USART2_IRQn 38

#endif /* STM32F446RE_H */