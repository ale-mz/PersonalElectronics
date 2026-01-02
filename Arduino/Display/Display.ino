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
  //Protocolo de entrada//
    menu();
}

void menu(){
  //Menu//
    lcd.setCursor(0,0);
      lcd.print("/Voy a manejar");
    lcd.setCursor(0,1);
      lcd.print("/Configuracion");
      delay(50);
  //Lectura de botones//
  if(BotonA == LOW){
    loop();      
  }
  if(BotonB == LOW){
    configuracion();     
  }
  //Se elige Opciones de Usuario//
    while(BotonA||BotonB == HIGH){
  //Lectura de botones//
    Serial.println(BotonA);
    Serial.println(BotonB);
    BotonA = digitalRead(PinA);
    BotonB = digitalRead(PinB);      
    }
    menu();
  }

void loop() {          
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
      break;
    }
}

void configuracion(){
  
}

void usuario(){
  //Menu del usuario//
  delay(50);
  //Control de plataforma//
  switch(VAR2){
    case 0:
    lcd.clear();
    lcd.setCursor(0,0);
      lcd.print("+Nombre");
    lcd.setCursor(0,1);
      lcd.print("+Tipo de sangre");
    delay(50);
    break;
    case 1:
    lcd.clear();
    lcd.setCursor(0,0);
      lcd.print("+Tipo de sangre");
    lcd.setCursor(0,1);
      lcd.print("+Marchamo");
    delay(50);
    break;
    case 2:
    lcd.clear();
    lcd.setCursor(0,0);
      lcd.print("+Marchamo");
    lcd.setCursor(0,1);
      lcd.print("+ID Automovil");
    delay(50);
      break;
    case 3:
    lcd.clear();
    lcd.setCursor(0,0);
      lcd.print("+ID Automovil");
    lcd.setCursor(0,1);
      lcd.print("#Regresar");
    delay(50);
      break;
}
  while(BotonB == HIGH){
    BotonB = digitalRead(PinB);
  }
  VAR2++;
  delay(150);
  BotonB = digitalRead(PinB);
  usuario();
}
