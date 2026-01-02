//Librerías//
//LCD Display//
#include <LiquidCrystal.h>
LiquidCrystal lcd(2, 3, 4, 5, 6, 7);

//Recibidor de señal//
char var;
//Led RGB
int Red = A4;
int Green = A3;
int Blue = A2;
//Botones//
int PinA = 8;
int PinB = 9;
int PinC = 10;
int PiEm = 11;
//Estado de botones//
int BotonA = 1;
int BotonB = 1;
int BotonC = 1;
int BtEmer = 1;
//Conteo de botones//
int VAR1 = 0;
int VAR2 = 0;
int VAR3 = 0;
int VARE = 0;
//Void Setup//
void setup() {
//Encendido//
//Definir pines//
  pinMode(PinA, INPUT);
  pinMode(PinB, INPUT);
  pinMode(PinC, INPUT);
  pinMode(PiEm, INPUT);
//Inicializar monitor//
  Serial.begin(9600);
//Inicializar LCD//
    lcd.begin(16,2);
//Ajustar y definir texto//
      lcd.setCursor(2,0);
        lcd.print("Thunderlight");
      lcd.setCursor(3,1);
        lcd.print("Bienvenido");
    delay(3500);
//Limpiar LCD//
    lcd.clear();
}
//Void Loop//
void loop() {
//Protocolo de entrada//
//Menu//
  Menu:
    lcd.setCursor(0,0);
      lcd.print("/Voy a manejar");
    lcd.setCursor(0,1);
      lcd.print("/Configuracion");
    delay(1000);
    Serial.print("Bt1");
    Serial.println(BotonA);
    Serial.print("Bt2");
    Serial.println(BotonB);
//Lectura de Botones//
    if(BotonA == LOW){
      goto ModoPiloto;      
                     }
    if(BotonB == LOW){
      goto configuracion;     
                     }
//Refresh//
    while(BotonA == HIGH && BotonB == HIGH){
//Lectura de Botones//
      BotonA = digitalRead(PinA);
      BotonB = digitalRead(PinB);      
                                 }
      goto Menu;

  ModoPiloto:
    var = Serial.read();
      switch(var){
        case 'r':
          lcd.clear();
          lcd.setCursor(3,0);
            lcd.print("Emergencia");
          analogWrite(Red, 255);
          analogWrite(Green, 0);
          analogWrite(Blue, 0);
          lcd.setCursor(0,1);
            lcd.print("Maneje a 15 Km/h");
          delay(500);
          goto ModoPiloto;
        break;
        case 'y':
          lcd.clear();
          lcd.setCursor(3,0);
            lcd.print("Precaucion");
          analogWrite(Red, 255);
          analogWrite(Green, 255);
          analogWrite(Blue, 0);
          lcd.setCursor(0,1);
            lcd.print("Maneje a 25 Km/h"),
          delay(500);
          goto ModoPiloto;
        break;
        case 'g':
          lcd.clear();
          lcd.setCursor(1,0);
            lcd.print("No hay alertas");
          lcd.setCursor(1,1);
            lcd.print("ID:TYT:AAA-000");
          analogWrite(Red, 0);
          analogWrite(Green, 255);
          analogWrite(Blue, 0);
          delay(500);
          goto ModoPiloto;
        break;
}

  configuracion:
    lcd.setCursor(0,0);
      lcd.print("/Usuario");
    lcd.setCursor(0,1);
      lcd.print("/Dispositivo");
    delay(50);  
    }
