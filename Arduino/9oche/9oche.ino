#include <SPI.h>
#include "nRF24L01.h" //Librerias del modulos nRF24L01+
#include "RF24.h"
RF24 radio(7, 8);//Declaracion de los pines de control CE y CSN para el modulo, se define "radio"
// Definicion de los canales de comunicacion 
byte canal_E[5] = {'l', 'i', 'n', 'e', '1'};//Canal de de Escritura del modulo Maestro
byte canal_L[5] = {'l', 'i', 'n', 'e', '2'};//Canal de de Lectura del modulo Mestro
char fun[3] = {'L', 'R', 'A'};
int segundos = 0;
int decimas = 0;
long milisegundos = 0;
int boton = 4;
int pausa = 5;
void setup(void)
{ 
  pinMode(7, OUTPUT);
  pinMode(8, OUTPUT);
  Serial.begin(115200);
  radio.begin(); //Inicio del modulo nRF24L01+
  radio.setRetries(15, 15);// Cinfiguracion del numero maximo de reintentos
  //Apertura de los canales de comunicacion
  radio.openWritingPipe(canal_E);
  radio.openReadingPipe(1, canal_L);
  Serial.println("Sistema de comunicacion con nRF24L01");
  Serial.println("Digite la letra de la variable a consultar al receptor");
  Serial.println("L=estado1, R=estado2, A=estado3");
  pinMode(boton, INPUT);
  pinMode(pausa, INPUT);
}
void loop(void){
  radio.stopListening(); // Paramos la escucha para poder escribir
  if (Serial.available()){
    int data = Serial.read();
  /*if(digitalRead(boton) == LOW){  //Restart button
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
  data == 'P';}
  if (segundos > 4){
  data == 'T';}*/
      if (data == 'L'){
      Serial.print("Estado #1");
      bool ok = radio.write(&fun[0], sizeof(fun[0])); //Envio de la funcion seleccionada
      if (ok)
        Serial.println("ok...");
      else
        Serial.println("failed");
      }else if (data == 'R'){
      Serial.print("Estado2");
      bool ok = radio.write(&fun[1], sizeof(fun[1])); //Envio de la funcion seleccionada
      if (ok)
      Serial.println("ok...");
      else
      Serial.println("failed");
      }else if (data == 'A'){
      Serial.print("Estado3");
      bool ok = radio.write(&fun[2], sizeof(fun[2])); //Envio de la funcion seleccionada
      if (ok)
      Serial.println("ok...");
      else
      Serial.println("failed");
      }radio.startListening();                      //Volvemos a la escucha
      unsigned long started_waiting_at = millis();
      bool timeout = false;
      while ( ! radio.available() && ! timeout )       // Esperamos 200ms
        if (millis() - started_waiting_at > 200 )
          timeout = true;
      if ( timeout )
        Serial.println("Error, No ha habido respuesta a tiempo");
      }
    }
  

