UART_Triggered_Mini_Debugger

Target microcontroller: STM32F446RE

To execute project follow the following:

1. Open command prompt and navigate to project folder.
2. Run "make project" command.
3. Run "make load" command.
4. Open another command prompt window and naviagate to project folder.
5. Run "arm-none-eabi-gdb" command.
6. Run "target remote localhost:3333" command.
7. Run "monitor reset init" command.
8. Run "monitor flash write_image erase debugger.elf" command.
9. Run "monitor reset init" command.
10. Run "monitor resume" command.
11. Open tera term and select appropriate serial port.
12. Goto setup and select serial port.
13. Change speed to 115200 (Baud Rate) and click OK.
14. Press the reset button on microcontroller.
15. Press "D" to see register dump.
16. Press "R" to resume execution.