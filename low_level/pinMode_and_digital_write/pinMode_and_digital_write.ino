
#define PIN PC5
#define PIN_DATA DDRC
#define PIN_PORT PORTC

void setup() {
  PIN_DATA |= (1 << PIN);
}

void loop() {
  PIN_PORT |= (1 << PIN);
  delay(200);
  PIN_PORT &= ~(1 << PIN);
  delay(1000);
}
