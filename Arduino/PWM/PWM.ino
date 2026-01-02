int DTCY;

void setup() {
  DDRD |= B00010000;
  DDRB &= B11111110;
  DDRC &= B00000000;
  
  TCCR0A = B00100011;
  TCCR0B = B00000010;
  OCR0B = 127;
}

void loop() {
  DTCY = analogRead(0);
  OCR0B = DTCY/4;
  if(PINB == 0){
    TCCR0B = B00000010;
  }
  if(PINB == 1){
    TCCR0B = B00000001;
  }
}
