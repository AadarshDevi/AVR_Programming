
#define F_CPU 1600000UL // Internal Clock Speed --> 1.6MHz

#define __SFR_OFFSET 0x20
// #define _SFR_IO8(io_addr) ((io_addr) + __SFR_OFFSET)
// typedef unsigned int uint8_t; // __attribute__((__mode__(__QI__)));
#define _MMIO_BYTE(mem_addr) (*(volatile unsigned int *)(mem_addr))
#define _SFR_IO8(io_addr) _MMIO_BYTE((io_addr) + __SFR_OFFSET)

#define DDRB    _SFR_IO8(0x17)
#define PORTB   _SFR_IO8(0x18)

#define DDB2 2
#define PB2 2

// typedef unsigned int uint16_t; // __attribute__ ((__mode__ (__HI__)));
void _delay_loop_2(unsigned int __count)
{
    __asm__ volatile (
        "1: sbiw %0,1" "\n\t"
        "brne 1b"
        : "=w" (__count)
        : "0" (__count)
    );
}
void
_delay_ms(double __ms)
{
    double __tmp ;
    unsigned int __ticks;
    __tmp = ((F_CPU) / 4e3) * __ms;
    if (__tmp < 1.0)
        __ticks = 1;
    else if (__tmp > 65535)
    {
        //	__ticks = requested delay in 1/10 ms
        __ticks = (unsigned int) (__ms * 10.0);
        while(__ticks)
        {
            // wait 1/10 ms
            _delay_loop_2(((F_CPU) / 40000));
            __ticks --;
        }
        return;
    }
    else
        __ticks = (unsigned int)__tmp;
    _delay_loop_2(__ticks);

}

int main () {
    DDRB |= (1 << DDB2);
    while (1) {
        PORTB |= (1 << PB2);
        _delay_ms(500);
        PORTB &= ~(1 << PB2);
        _delay_ms(2000);
    }
    return 0;
}