
#include <avr/io.h>
#include <util/delay.h>

#define F_CPU 8000000UL // 8MHz

//                   	328P_PORTX 		UNO_PIN   	328P_PHYSICAL   328P_PORTX
#define LED_PIN_RED		PC5   			// 19       // 28           // PC5
#define LED_PIN_BLUE  	PB1				// 9        // 15           // PB1
#define BUZZER_PIN    	PC1				// 15       // 24           // PC1

int main() {
  DDRC |= (1 << LED_PIN_RED);
  DDRB |= (1 << LED_PIN_BLUE);
  DDRC |= (1 << BUZZER_PIN);

  while (1) {
    PORTC |= (1 << LED_PIN_RED);
    PORTB &= ~(1 << LED_PIN_BLUE);
    _delay_ms(498);
    PORTC |= (1 << BUZZER_PIN);
    _delay_ms(50);
    PORTC &= ~(1 << BUZZER_PIN);
    _delay_ms(50);
    PORTC |= (1 << BUZZER_PIN);
    _delay_ms(25);
    PORTC &= ~(1 << BUZZER_PIN);
    _delay_ms(348);
    PORTC &= ~(1 << LED_PIN_RED);
    PORTB |= (1 << LED_PIN_BLUE);
    _delay_ms(1000);
  }
  return 0;
}
  

