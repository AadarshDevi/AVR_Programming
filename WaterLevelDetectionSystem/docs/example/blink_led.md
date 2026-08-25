# Blink LED

## Arduino

## AVR

```c++
#define F_CPU 1600000UL // Internal Clock Speed --> 1.6MHz

#include <avr/io.h>
#include <util/delay.h>
int main () {
    DDRB |= (1 << PB2);
    while (1) {
        PORTB |= (1 << PB2);
        _delay_ms(1000);
        //_delay_ms(63);
        PORTB &= ~(1 << PB2);
        _delay_ms(1000);
        //_delay_ms(125);
    }
    return 0;
}
```

## C

## ASM