CC = arm-none-eabi-gcc
CFLAGS = -c -mcpu=cortex-m4 -mthumb -std=gnu11
LDFLAGS = -nostdlib -T stm32_ls.ld -Wl,-Map=debugger.map

project : debugger.elf

main.o : main.c
	$(CC) $(CFLAGS) $^ -o $@

uart.o : uart.c
	$(CC) $(CFLAGS) $^ -o $@

gpio.o : gpio.c
	$(CC) $(CFLAGS) $^ -o $@

debugger.o : debugger.c
	$(CC) $(CFLAGS) $^ -o $@

interrupt_handler.o : interrupt_handler.c
	$(CC) $(CFLAGS) $^ -o $@

stm32f446_startup.o : stm32f446_startup.c
	$(CC) $(CFLAGS) $^ -o $@

debugger.elf : main.o uart.o gpio.o debugger.o interrupt_handler.o stm32f446_startup.o
	$(CC) $(LDFLAGS) $^ -o $@

load :
	openocd -f board/st_nucleo_f4.cfg

clean :
	del -f *.o *.elf *.map