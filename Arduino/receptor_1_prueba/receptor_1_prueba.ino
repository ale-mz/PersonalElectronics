#include <SPI.h>
#include <RF24.h>
RF24 thunderlights(9, 10); // CE, CSN
const byte conexionuno[6] = "00001"; 
int motor = 2;
int botonemergencia = 3;
int red = 6;
int blue = 7;
int green = 8;
void setup() {
Serial.begin(9600); 
thunderlights.begin();
  thunderlights.openReadingPipe(0, conexionuno);
  thunderlights.setPALevel(RF24_PA_MAX);
  thunderlights.startListening();
  pinMode(motor,OUTPUT);
  pinMode(botonemergencia,INPUT);
  pinMode(red,OUTPUT);
  pinMode(green,OUTPUT);
  pinMode(blue,OUTPUT);
}
void transitolento(){ 
  digitalWrite(motor,LOW);
  digitalWrite(red,HIGH); 
  digitalWrite(blue,LOW);  
  digitalWrite(green,LOW);
  Serial.print("Ruta alterna");
}
void transitorapido(){  
  digitalWrite(motor,LOW);
  digitalWrite(red,LOW); 
  digitalWrite(blue,LOW);  
  digitalWrite(green,HIGH);
  Serial.print("Via util");
}
void accidente(){
  digitalWrite(motor,LOW);
  digitalWrite(red,HIGH); 
  digitalWrite(blue,LOW);   
  digitalWrite(green,HIGH);
  Serial.print("Precaucion");
}
void lavadovial(){
  digitalWrite(motor,HIGH);
  digitalWrite(red,HIGH); 
  digitalWrite(blue,LOW);   
  digitalWrite(green,HIGH);
  Serial.print("limpieza en via");
}
void loop() {
  if (thunderlights.available()) {
  char mensaje[32] = ""; 
  thunderlights.read(&mensaje, sizeof(mensaje)); 
  Serial.println(mensaje);
  char estado; 
  thunderlights.read(&estado, 1);
  if (sizeof(estado)>0) {
    switch(estado) {
     case '1': transitolento();
     break;
     case '2': transitorapido();
     break;
     case '3': accidente();
     break;    
     case '4': lavadovial();
     break;
    }
  }
 }
}
