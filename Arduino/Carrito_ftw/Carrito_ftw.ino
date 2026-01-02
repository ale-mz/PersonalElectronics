#include <SoftwareSerial.h> 

SoftwareSerial Bt (10, 11); //RX TX//

int led_frente_izquierda = 2;
int led_frente_derecha = 3;
int led_trasero_izquierda = 4;
int led_trasero_derecha = 5;
int Motor_arriba_izquierda = 6;
int Motor_arriba_derecha = 7;
int Motor_abajo_izquierda = 8;
int Motor_abajo_derecha = 9;
int Parking_leds = 13;
int Botton = 12;
char val;
char val2;
 
void setup() {
  pinMode (2 , OUTPUT);
  pinMode (3 , OUTPUT);
  pinMode (4 , OUTPUT);
  pinMode (5 , OUTPUT);
  pinMode (6 , OUTPUT);
  pinMode (7 , OUTPUT);
  pinMode (8 , OUTPUT);
  pinMode (9 , OUTPUT);
  pinMode (12, INPUT);

  Serial.begin(9600); 
  Serial.println("ingrese letra");
}
void ir_atras(){
  digitalWrite (led_frente_izquierda,LOW); 
  digitalWrite (led_frente_derecha,LOW);
  digitalWrite (Motor_arriba_izquierda,LOW); 
  digitalWrite (Motor_arriba_derecha,LOW);
  digitalWrite (Motor_abajo_izquierda,HIGH);
  digitalWrite (Motor_abajo_derecha,HIGH);
  digitalWrite (led_trasero_izquierda,HIGH); 
  digitalWrite (led_trasero_derecha,HIGH);
  digitalWrite (Parking_leds,LOW);
}
void ir_adelante(){
  digitalWrite (led_frente_izquierda,LOW); 
  digitalWrite (led_frente_derecha,LOW);
  digitalWrite (Motor_arriba_izquierda,HIGH); 
  digitalWrite (Motor_arriba_derecha,HIGH);
  digitalWrite (Motor_abajo_izquierda,HIGH);
  digitalWrite (Motor_abajo_derecha,HIGH);
  digitalWrite (led_trasero_izquierda,LOW); 
  digitalWrite (led_trasero_derecha,LOW);
  digitalWrite (Parking_leds,LOW);
}
void ir_izquierda(){
  digitalWrite (led_frente_izquierda,HIGH); 
  digitalWrite (led_frente_derecha,LOW);
  digitalWrite (Motor_arriba_izquierda,HIGH); 
  digitalWrite (Motor_arriba_derecha,LOW);
  digitalWrite (Motor_abajo_izquierda,HIGH);
  digitalWrite (Motor_abajo_derecha,HIGH);
  digitalWrite (led_trasero_izquierda,HIGH); 
  digitalWrite (led_trasero_derecha,LOW);
  digitalWrite (Parking_leds,LOW);
}


void ir_derecha(){
  digitalWrite (led_frente_izquierda,LOW); 
  digitalWrite (led_frente_derecha,HIGH);
  digitalWrite (Motor_arriba_izquierda,LOW); 
  digitalWrite (Motor_arriba_derecha,HIGH);
  digitalWrite (Motor_abajo_izquierda,HIGH);
  digitalWrite (Motor_abajo_derecha,HIGH);
  digitalWrite (led_trasero_izquierda,LOW); 
  digitalWrite (led_trasero_derecha,HIGH);
  digitalWrite (Parking_leds,LOW);
}
void hacer_comando(){
  if(Serial.available()){
    val= Serial.read();
    digitalRead (11);
    Serial.println(val);
    Serial.begin(9600); 
    Serial.println(val);
    Serial.begin(9600);
  }
  if (val=='s'||val=='S'){
    ir_atras();
  }else if (val=='w'||val=='W'){
    ir_adelante();
  }else if (val=='a'||val=='A'){
    ir_izquierda();
  }else if (val=='d'||val=='D'){
    ir_derecha();
}
}

void loop() {
  hacer_comando();
}
