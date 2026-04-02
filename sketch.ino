#define LED_PIN 9
#define BUTTON_PIN 8

volatile int systemOn = 0;

void setup() {

  DDRB |= (1 << PB1);

  DDRB &= ~(1 << PB0);
  PORTB |= (1 << PB0);

  TCCR1A = 0;
  TCCR1B = 0;

  TCCR1B |= (1 << WGM12);
  OCR1A = 15624;

  TCCR1B |= (1 << CS12) | (1 << CS10);
  TIMSK1 |= (1 << OCIE1A);

  sei();
}

void loop() {
  while (1) {
    if (!(PINB & (1 << PB0))) {
      systemOn = !systemOn;
      for (volatile long i = 0; i < 200000; i++);
    }
  }
}

ISR(TIMER1_COMPA_vect) {
  if (systemOn) {
    int value = analogRead(A0);
    int brightness = value / 4;
    if (brightness > 128) {
      PORTB |= (1 << PB1);
    } else {
      PORTB &= ~(1 << PB1);
    }
  } else {
    PORTB &= ~(1 << PB1);
  }
}