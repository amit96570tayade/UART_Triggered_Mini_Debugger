#ifndef COMMON_H
#define COMMON_H

/* Run critical code without being interrupted */
#define DISABLE_INTERRUPTS() \
    do {\
        asm volatile ("CPSID I\n" ::: "memory");\
    } while (0)

/* Allow interrupts again after critical section */
#define ENABLE_INTERRUPTS() \
    do{\
        asm volatile ("CPSIE I\n" ::: "memory");\
    } while (0)

/* Sleep the CPU until an interrupt needs attention */
#define WAIT_FOR_INTERRUPT() \
    asm volatile ("WFI\n" ::: "memory")

#endif