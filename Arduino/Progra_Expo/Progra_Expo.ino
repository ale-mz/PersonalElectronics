//Librerías
#include <DHT.h>
#include <DHT_U.h>
  #define DHTPIN A2 
  #define DHTTYPE DHT11
    DHT dht(DHTPIN, DHTTYPE);

#include <LiquidCrystal.h>
  LiquidCrystal lcd(12, 11, 5, 4, 3, 2);

#include "RTClib.h"
  RTC_DS3231 rtc;
  DateTime date;
#include <Wire.h>

    
//Variables

float val;
float milivolts;
float TempGround;

String daysOfTheWeek[7] = { "Domingo", "Lunes", "Martes", "Miercoles", "Jueves", "Viernes", "Sabado" };
String monthsNames[12] = { "Enero", "Febrero", "Marzo", "Abril", "Mayo",  "Junio", "Julio","Agosto","Septiembre","Octubre","Noviembre","Diciembre" };

int mortalidad;
int sensorValue = A1;

int THumidityG = 0;
int TTemperatureG = 0;
int TSalinityG = 0;
int THumidity = 0;
int TTemperature = 0;
int TMortalidad = 0;
int TTurfemale = 0;
int TTurmale = 0;

String THora;
String TMin;
String TSeg;

const int button = 22;
int buttonstatus = 0;
const int Shotbutton = 23;
int shotstatus = 0;

int buttonstate = 0;
int shotstate = 0;

int led = 10;

 //Void Setup

void setup() {

  DateTime now = rtc.now();

  pinMode (22,INPUT);
  pinMode (23,INPUT);
  pinMode (10,OUTPUT);

   if (!rtc.begin()) {
      Serial.println(F("Couldn't find RTC"));
      while (1);
   }

   if (rtc.lostPower()) {
    rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
   }
  
    lcd.begin(16, 2);
    lcd.setCursor(3,0);
    lcd.print("Bienvenidos");
    lcd.setCursor(5,1);
    lcd.print("TorLab");
    delay(2000);
    lcd.clear();
      Serial.begin(9600);
 
   delay(3000);

        dht.begin();  
}

//Void Loop
void loop() {
  
  shotstatus = 0;
  shotstate = 0;
  buttonstatus = 0;
  buttonstate = 0;

  delay (1000);
      lcd.clear();
    lcd.setCursor(0,0);
      lcd.print("Medir variables");
    lcd.setCursor(0,1);
      lcd.print("Activar gatillo");
            shotstatus = digitalRead(Shotbutton);
              if(shotstatus>shotstate){
                trigger();
                shotstate = shotstatus;
              }
  }
          
void trigger(){
  
  delay (50);
  lcd.clear();
    lcd.setCursor(3,0);
  lcd.print("Espere...");

    Serial.print(date.year(), DEC);
   Serial.print('/');
   Serial.print(date.month(), DEC);
   Serial.print('/');
   Serial.print(date.day(), DEC);
   Serial.print(" (");
   Serial.print(daysOfTheWeek[date.dayOfTheWeek()]);
   Serial.print(") ");
   Serial.print(date.hour(), DEC);
   Serial.print(':');
   Serial.print(date.minute(), DEC);
   Serial.print(':');
   Serial.print(date.second(), DEC);
   Serial.println();
     
  delay(5000);
    float receptor;
    val = analogRead(A3);
    val = (val*5.6);
    val = map(val,0,1023,-10,85);
     int TempGround = (val);
      Serial.print("Temperatura de Tierra:");
        Serial.print(val);
      Serial.println("*C");

  delay(1000);
    float h = dht.readHumidity();
    float t = dht.readTemperature();
    float f = dht.readTemperature(true);

  if (isnan(h) || isnan(t) || isnan(f)) {
    Serial.println("Error obteniendo los datos del sensor DHT11");
    return;
  }
    float hif = dht.computeHeatIndex(f, h);
    float hic = dht.computeHeatIndex(t, h, false);

    Serial.print("Humedad: ");
      Serial.print(h);
    Serial.print(" %\t");
    Serial.print("Temperatura: ");
      Serial.print(t);
    Serial.print(" *C ");
      Serial.print(f);
    Serial.print(" *F\t");
    Serial.print("Índice de calor: ");
      Serial.print(hic);
    Serial.print(" *C ");
      Serial.print(hif);
    Serial.println(" *F");

    
  delay(1000);
    int val2 = analogRead(sensorValue);
    int val3 = (val2*100/1024);
    int HumiditySoil = (val3*4);
      Serial.print ("Humedad de la Tierra:");
        Serial.print (HumiditySoil);
      Serial.println ("%");

  delay(1000);
    float val4 = (1/val2);
    float val5 = (val4*3);
    float Salinity = (val5/5);
      Serial.print ("Salinidad:");
        Serial.print (Salinity);
      Serial.println ("g/l");

  delay(1000);
     int Turfemale;
    int Turmale;
    if (TempGround<25){
       Turmale = 100;
       Turfemale = 0;
       mortalidad = map(TempGround,25,0,0,100);
    }if (TempGround>32){
       Turmale = 0;
       Turfemale = 100; 
       mortalidad = map(TempGround,32,60,0,100);    
    }
      switch (TempGround){
        case 25:
          mortalidad = 0;
          Turmale = 100;
          Turfemale = 0;
            break;
        case 26:
          mortalidad = 0;
          Turmale = 90;
          Turfemale = 10;
            break;
        case 27:
          mortalidad = 0;
          Turmale = 80;
          Turfemale = 20;
            break;
        case 28:
          mortalidad = 0;
          Turmale = 70;
          Turfemale = 30;
            break;
        case 29:
          mortalidad = 0;
          Turmale = 60;
          Turfemale = 40;
            break;
        case 30:
          mortalidad = 0;
          Turmale = 50;
          Turfemale = 50;
            break;  
        case 31:
          mortalidad = 0;
          Turmale = 25;
          Turfemale = 75;
            break;  
        case 32:
          mortalidad = 0;
          Turmale = 0;
          Turfemale = 100;
            break; 
    }
      

        THumidityG = HumiditySoil;
        TTemperatureG = TempGround;
        TSalinityG = Salinity;
        THumidity = h;
        TTemperature = t;
        TMortalidad = mortalidad;
        TTurfemale = Turfemale;
        TTurmale = Turmale;
        THora = (date.hour());
        TMin = (date.minute());
        TSeg= (date.second());
        
           lcd.clear();
             lcd.setCursor(5,0);
           lcd.print("Listo");
             lcd.setCursor(3,1);
           lcd.print("Presione OK");
           
      for(buttonstatus = 0; buttonstatus<1; buttonstatus){
        buttonstatus = digitalRead(button);
        delay(10);
      }
          if(buttonstatus>buttonstate){
              buttonstate = buttonstatus;
              resultados();
       }
}
}

void resultados(){

  buttonstatus = 0;
  buttonstate = 0;

    lcd.clear();
      lcd.setCursor(1,0);
    lcd.print("Hora de Captura");
      lcd.setCursor(4,1);
   lcd.print(THora);
      lcd.setCursor(6,1);
    lcd.print(":");
      lcd.setCursor(7,1);
    lcd.print(TMin);
      lcd.setCursor(9,1);
    lcd.print(":");
      lcd.setCursor(10,1);
    lcd.print(TSeg);

     delay(1000);

  for(buttonstatus = 0; buttonstatus<1; buttonstatus){
    buttonstatus = digitalRead(button);
      delay(10);
  }
  
    if(buttonstatus>buttonstate){
      buttonstate = buttonstatus;  
        goto tempamb;
    }

tempamb:
     
  buttonstatus = 0;
  buttonstate = 0;
  
  lcd.clear();
    lcd.setCursor(0,0);
  lcd.print("Temp (Ambiente)");
    lcd.setCursor(0,1);
  lcd.print(TTemperature);
    lcd.setCursor(5,1);
  lcd.print("*C");

  delay(1000);

  for(buttonstatus = 0; buttonstatus<1; buttonstatus){
    buttonstatus = digitalRead(button);
      delay(10);
  }
  
    if(buttonstatus>buttonstate){
      buttonstate = buttonstatus;  
        goto humedadamb;
    }

humedadamb :

  buttonstatus = 0;
  buttonstate = 0;

  lcd.clear();
    lcd.setCursor(0,0);
  lcd.print("Temp (Tierra)");
    lcd.setCursor(0,1);
  lcd.print(TTemperatureG);
    lcd.setCursor(5,1);
  lcd.print("*C");

  delay(1000);

  for(buttonstatus = 0; buttonstatus<1; buttonstatus){
    buttonstatus = digitalRead(button);
      delay(10);
  }
  
    if(buttonstatus>buttonstate){
      buttonstate = buttonstatus;  
        goto tempground;
    }

tempground:

  buttonstatus = 0;
  buttonstate = 0;

  lcd.clear();
    lcd.setCursor(0,0);
  lcd.print("Hum (Ambiente)");
    lcd.setCursor(0,1);
  lcd.print(THumidity);
    lcd.setCursor(5,1);
  lcd.print("%");

  delay(1000);

  for(buttonstatus = 0; buttonstatus<1; buttonstatus){
    buttonstatus = digitalRead(button);
      delay(10);
  }
  
    if(buttonstatus>buttonstate){
      buttonstate = buttonstatus;  
        goto humground;
    }

humground:

  buttonstatus = 0;
  buttonstate = 0;

  lcd.clear();
    lcd.setCursor(0,0);
  lcd.print("Hum (Tierra)");
    lcd.setCursor(0,1);
  lcd.print(THumidityG);
    lcd.setCursor(5,1);
  lcd.print("%");

  delay(1000);

  for(buttonstatus = 0; buttonstatus<1; buttonstatus){
    buttonstatus = digitalRead(button);
      delay(10);
  }
  
    if(buttonstatus>buttonstate){
      buttonstate = buttonstatus;  
        goto saliground;
    }

saliground:

  buttonstatus = 0;
  buttonstate = 0;

  lcd.clear();
    lcd.setCursor(0,0);
  lcd.print("Sal (Tierra)");
    lcd.setCursor(0,1);
  lcd.print(TSalinityG);
    lcd.setCursor(5,1);
  lcd.print("g/l");

  delay(1000);

  for(buttonstatus = 0; buttonstatus<1; buttonstatus){
    buttonstatus = digitalRead(button);
      delay(10);
  }
  
    if(buttonstatus>buttonstate){
      buttonstate = buttonstatus;  
        goto mort;
    }

mort:

  buttonstatus = 0;
  buttonstate = 0;

  lcd.clear();
    lcd.setCursor(3,0);
  lcd.print("Mortalidad");
    lcd.setCursor(6,1);
  lcd.print(TMortalidad);
    lcd.setCursor(9,1);
  lcd.print("%");

  delay(1000);

  for(buttonstatus = 0; buttonstatus<1; buttonstatus){
    buttonstatus = digitalRead(button);
      delay(10);
  }
  
    if(buttonstatus>buttonstate){
      buttonstate = buttonstatus;  
        goto tursex;
    }

tursex:

  buttonstatus = 0;
  buttonstate = 0;

  lcd.clear();
    lcd.setCursor(0,0);
  lcd.print("Hembras");
    lcd.setCursor(8,0);
  lcd.print(TTurfemale);
    lcd.setCursor(12,0);
  lcd.print("%");
    lcd.setCursor(0,1);
  lcd.print("Machos");
    lcd.setCursor(8,1);
  lcd.print(TTurmale);
    lcd.setCursor(12,1);
  lcd.print("%");

  delay(1000);

  for(buttonstatus = 0; buttonstatus<1; buttonstatus){
    buttonstatus = digitalRead(button);
      delay(10);
  }
  
    if(buttonstatus>buttonstate){
      buttonstate = buttonstatus;  
        loop();
    }
}
