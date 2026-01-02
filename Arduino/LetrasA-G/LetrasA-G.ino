
byte Letras[7] = {B00001000, //A
                  B00000011, //b
                  B01000110, //C
                  B00100001, //d
                  B00000110, //E
                  B00001110, //F
                  B00000010};//G

void setup() {
  
  DDRD = B11111111; //Todos los PORTD OUTPUT
  DDRC = B00000011; //Puertos 0 y 1 PORTC OUTPUT; Puertos 2-7 INPUT
  
}

void loop() {
    for(int unit=0; unit<7; unit++){
      PORTD = Letras[unit];
      PORTC = B00000010;
      delay(100);
      PORTD = Letras[unit];
      PORTC = B00000001;
      delay(100);
    }
    delay(100);
  }
