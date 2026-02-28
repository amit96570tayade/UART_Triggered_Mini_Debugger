#ifndef DEBUGGER_H
#define DEBUGGER_H

#include <stdint.h>

/* Stores a snapshot of CPU registers for debugging */
typedef struct
{
    uint32_t r[16];        /* R0–R15 (general registers, SP, LR, PC) */
    uint32_t psr;          /* Program status register */
    uint32_t msp;          /* Main stack pointer */
    uint32_t psp;          /* Process stack pointer */
    uint32_t basepri;      /* Interrupt priority mask */
    uint32_t faultmask;    /* Fault masking state */
    uint32_t primask;      /* Global interrupt mask */
    uint32_t control;      /* CPU control register */
} cpuRegisters;

/* Capture current CPU state into a global structure */
void debuggerCaptureState(void);

/* Send captured CPU state over UART */
void debuggerTransmitState(void);

/* Halt execution, dump state, and wait for resume command */
void debuggerHaltResume(void);

#endif /* DEBUGGER_H */