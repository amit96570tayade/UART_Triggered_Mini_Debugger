/* Entry point for the firmware */
ENTRY(Reset_Handler)

/* Define available memory regions */
MEMORY
{
    FLASH(rx) : ORIGIN = 0x08000000, LENGTH = 512K  /* Flash memory, read/execute */
    SRAM(rwx) : ORIGIN = 0x20000000, LENGTH = 128K  /* SRAM, read/write/execute */
}

/* Stack pointer initialized at top of SRAM */
_estack = ORIGIN(SRAM) + LENGTH(SRAM);

/* Define max heap and stack sizes (optional) */
__max_heap_size  = 0x200;
__max_stack_size = 0x400;

SECTIONS
{
    /* Code section: ISR vector table, program text, and read-only data */
    .text :
    {
        . = ALIGN(4);               /* Align to 4-byte boundary */
        *(.isr_vector_tbl)          /* Interrupt vector table */
        *(.text)                    /* Program code */
        *(.rodata)                  /* Read-only data */
        . = ALIGN(4);               /* Ensure alignment */
        _etext = .;                 /* End of text section */
    } > FLASH                       /* Place in Flash memory */

    /* Initialized data section: variables with initial values */
    .data :
    {
        . = ALIGN(4);
        _sdata = .;                 /* Start of data section */
        *(.data)                    /* All initialized data */
        . = ALIGN(4);
        _edata = .;                 /* End of data section */
    } > SRAM AT> FLASH              /* Load from Flash, run in SRAM */

    /* Uninitialized data section (zero-initialized variables) */
    .bss :
    {
        . = ALIGN(4);
        _sbss = .;                  /* Start of BSS section */
        *(.bss)                     /* All uninitialized variables */
        . = ALIGN(4);
        _ebss = .;                  /* End of BSS section */
    } > SRAM
}