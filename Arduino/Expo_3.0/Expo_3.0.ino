//Library

//Dht11 Library 
#include <DHT.h>
#include <DHT_U.h>
  #define DHTPIN 10 
  #define DHTTYPE DHT11
    DHT dht(DHTPIN, DHTTYPE);

//RTC Library
#include "RTClib.h"
 RTC_DS1307 rtc;

#include <Wire.h>

//SD
#include <SPI.h>
#include <SD.h>

//LowPower
#include <LowPower.h>

//Variables: 
//RTC 
char daysOfTheWeek[7][12] = { "Domingo", "Lunes", "Martes", "Miercoles", "Jueves", "Viernes", "Sabado" };

//Freezing variables
int mortalidad = 0;
int Turfemale = 0;
int Turmale = 0;
int Temp = 0;

//SD
File myFile;

//Setup
void setup() {

  //Serial Port

  Serial.begin(9600);

  //RTC
  
  if (!rtc.begin()) {
      Serial.println(F("Couldn't find RTC"));
      while (1);
   }
   
  if (! rtc.isrunning()) {
    Serial.println("RTC is NOT running!");
    rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
   }

   //DHT
   
   dht.begin();  

   //Stand By
   LowPower.powerDown(SLEEP_30MS, ADC_OFF, BOD_ON);  

   //Clock

    for (int s=0; s <=10; s++){
      Serial.print("s = ");
      Serial.println(s);
      delay(1000);
      }

  //SD
  while (!Serial) {
    }

  Serial.print("Initializing SD card...");

  if (!SD.begin(8)) {
    Serial.println("initialization failed!");
    return;
  }
  Serial.println("initialization done.");

  //Headline table

  myFile = SD.open("test.txt", FILE_WRITE);

  if (myFile) {
  Serial.print("Writing to test.txt...");

  myFile.print("Fecha;");
  myFile.print("Hora;");
  myFile.print("Humedad;");
  myFile.print("Temperatura(C);");
  myFile.print("Temperatura(F);");
  myFile.print("Índice de Temperatura(C);");
  myFile.print("Índice de Temperatura(F);");
  myFile.print("Mortalidad;");
  myFile.print("Tortugas Hembra;");
  myFile.println("Tortugas Macho;");

  myFile.close();
    Serial.println("done.");
  } else {
    Serial.println("error opening test.txt");
  }
}

void printData(){

  DateTime now = rtc.now();

  //SD open
  myFile = SD.open("test.txt", FILE_WRITE);
  
  //Writting time on SD
  if (myFile) {
    Serial.print("Writing to test.txt...");
   myFile.print(now.year(), DEC);
   myFile.print("/");
   myFile.print(now.month(), DEC);
   myFile.print("/");
   myFile.print(now.day(), DEC);
   myFile.print(";");
   myFile.print(now.hour(), DEC);
   myFile.print(":");
   myFile.print(now.minute(), DEC);
   myFile.print(":");
   myFile.print(now.second(), DEC);
   myFile.print(";");

    myFile.close();
    Serial.println("done.");
  } else {
    Serial.println("error opening test.txt");
  }

  delay(2000);

   //DHT Variables
   float h = dht.readHumidity();
   float t = dht.readTemperature();
   float f = dht.readTemperature(true);

  if (isnan(h) || isnan(t) || isnan(f)) {
    Serial.println("Error obteniendo los datos del sensor DHT11");
    return;
  }
    float hif = dht.computeHeatIndex(f, h);
    float hic = dht.computeHeatIndex(t, h, false);

    //Writting enviroment data on SD
  myFile = SD.open("test.txt", FILE_WRITE);
  
    if (myFile) {
    Serial.print("Writing to test.txt...");

    myFile.print("PH");
      myFile.print(h);
    myFile.print(" %\t;");
      myFile.print(t);
    myFile.print(" *C ;");
      myFile.print(f);
    myFile.print(" *F\t;");
      myFile.print(hic);
    myFile.print(" *C ;");
      myFile.print(hif);
    myFile.print(" *F;");

     myFile.close();
    Serial.println("done.");
  } else {
    Serial.println("error opening test.txt");
  }

  delay(2000);

  //Mortality and turtle male/female variables 
  
  Temp = dht.readTemperature();
  
  if (Temp<25){
       Turmale = 100;
       Turfemale = 0;
       mortalidad = map(Temp,25,0,0,100);
    }if (Temp>32){
       Turmale = 0;
       Turfemale = 100; 
       mortalidad = map(Temp,32,60,0,100);    
    switch (Temp){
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
    }
    //Writting Data on SD

    myFile = SD.open("test.txt", FILE_WRITE);
    
    if (myFile) {
    Serial.print("Writing to test.txt...");
    myFile.print("no");
    myFile.print(mortalidad);
    myFile.print("%;");
    myFile.print(Turfemale);
    myFile.print("%;");
    myFile.print(Turmale);
    myFile.println("%;");

    myFile.close();
    Serial.println("done.");
  } else {
    Serial.println("error opening test.txt");
  }


  delay(2000);

}

  void loop(){
  //Clock
    for (int i=0; i <=20; i++){
      Serial.print("i = ");
      Serial.println(i);
      delay(1000);
      }

  myFile = SD.open("test.txt");
  if (myFile) {
    Serial.println("test.txt:");
    
    while (myFile.available()) {
      Serial.write(myFile.read());
    }
    myFile.close();
  } else {
    Serial.println("error opening test.txt");
  }
  
  LowPower.powerDown(SLEEP_120MS, ADC_OFF, BOD_ON);  
  printData();
}

