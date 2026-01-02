#include <Servo.h>
#include <SoftwareSerial.h>


SoftwareSerial MyUSB (10,11); //RX,TX//
Servo myservo;
 
int vel;
int vel2 = vel + 60;
char val;
char val2;


void setup() {
  
   myservo.attach(9);
   
  Serial.begin(9600); 
    Serial.println("ingrese letra");
}

void loop() {

   hacer_comando();
   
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
 else if (val=='d'||val=='D'){
    ir_derecha();
}
}

void ir_derecha(){  

   vel = 90;
   myservo.write(vel);              
   delay(1500);    
 
   vel = 180;
   myservo.write(vel);              
   delay(1500); 
 
   vel = 0;
   myservo.write(vel);              
   delay(1500);  
  }



