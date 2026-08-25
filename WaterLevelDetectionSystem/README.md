
# ATTiny85-20PU Pinout

![img.png](docs/res/attiny85-20pu-pinout.png)

# Converting C to ASM

1. Generate .Map .LIST .ELF
    ```
    /c/Users/CryosArtic/AppData/Local/Arduino15/packages/arduino/tools/avr-gcc/7.3.0-atmel3.6.1-arduino7/bin/avr-g++ -mmcu=attiny85 -DF_CPU=8000000UL -Os -o main.elf main.c -Wa,-adhlns=main.lst -Wl,-Map,main.map
    ```
   
2. Generate .Hex
    ```
    /c/Users/CryosArtic/AppData/Local/Arduino15/packages/arduino/tools/avr-gcc/7.3.0-atmel3.6.1-arduino7/bin/avr-objcopy -O ihex main.elf main.hex
    ```
   
3. Disassembler (Only if you want to read ASM)
    ```
    /c/Users/CryosArtic/AppData/Local/Arduino15/packages/arduino/tools/avr-gcc/7.3.0-atmel3.6.1-arduino7/bin/avr-objdump -h -S main.elf > main.final.lst
    ```
   
# Uploading Code to ATTiny85-20PU