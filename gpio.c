#include "gpio.h"

/* Configure GPIO pins used by peripherals */
void gpioInit(void)
{
    /* Enable clock for GPIOA */
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN;

    /* Set PA2 to alternate function mode */
    GPIOA->MODER &= ~(1 << 4);
    GPIOA->MODER |=  (1 << 5);

    /* Set PA3 to alternate function mode */
    GPIOA->MODER &= ~(1 << 6);
    GPIOA->MODER |=  (1 << 7);

    /* Select alternate function for PA2 (AF7) */
    GPIOA->AFRL |=  (1 << 8);
    GPIOA->AFRL |=  (1 << 9);
    GPIOA->AFRL |=  (1 << 10);
    GPIOA->AFRL &= ~(1 << 11);

    /* Select alternate function for PA3 (AF7) */
    GPIOA->AFRL |=  (1 << 12);
    GPIOA->AFRL |=  (1 << 13);
    GPIOA->AFRL |=  (1 << 14);
    GPIOA->AFRL &= ~(1 << 15);
}