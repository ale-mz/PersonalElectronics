#include <SPI.h>
#include <RF24.h>
RF24 thunderlights(9, 10); // CE, CSN
const byte conexionuno[6] = "00001";
//const byte conexiondos[6] = "00011";
int segundos = 0;
int decimas = 0;
long milisegundos = 0;
int botonemergencia = 3;
int boton = 4;
int pausa = 5;
void setup() {
Serial.begin(9600);
thunderlights.begin();
  thunderlights.openWritingPipe(conexionuno);
//thunderlights.openWritingPipe(conexiondos);
  thunderlights.setPALevel(RF24_PA_MAX);
  thunderlights.stopListening();
  pinMode(botonemergencia, INPUT);
  pinMode(boton, INPUT);
  pinMode(pausa, INPUT);
} 
void loop() {   
  const char mensaje[] = "Seguridad y comodidad vial"; 
  char estado; 
  if(digitalRead(boton) == LOW){  //Restart button
    segundos = 0;
    decimas = 0;
    delay(1000);
    Serial.println("Restart:");
    Serial.println(segundos);}
  if(digitalRead(pausa) == LOW){    //Pause/Play button
    while(digitalRead(pausa) == LOW);
    Serial.println("Pausa:");
    Serial.println(segundos);}
  milisegundos = millis();
  if(milisegundos % 100 == 0){ 
    decimas++;
    if(decimas == 100){ 
      decimas = 0;
      segundos++;}}
  if (segundos > 8){
  estado == 1;}
  if (segundos > 4){
  estado == 2;}
  if(digitalRead(botonemergencia) == LOW){
  estado == 3;}
  if (sizeof(estado) == 1) { 
  thunderlights.write(&estado, 1);}
  if (sizeof(estado) == 2) { 
  thunderlights.write(&estado, 2);} 
  if (sizeof(estado) == 3) { 
  thunderlights.write(&estado, 3);} 
  thunderlights.write(&mensaje, sizeof(mensaje));
  delay(1000);
}

