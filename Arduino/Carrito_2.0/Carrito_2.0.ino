  int vcc_motores = 11;
  int motor_adelante_derecha = 2;
  int motor_adelante_izquierda = 3;
  int direccional_delantera_derecha = 6;
  int direccional_delantera_izquierda = 7;
  int direccional_trasera_derecha = 8;
  int direccional_trasera_izquierda = 9;
  int parking_leds = 10;
  char val;
  
void setup() {
  
  pinMode (2 , OUTPUT);
  pinMode (3 , OUTPUT);
  pinMode (4 , OUTPUT);
  pinMode (5 , OUTPUT);
  pinMode (6 , OUTPUT);
  pinMode (7 , OUTPUT);
  pinMode (8 , OUTPUT);
  pinMode (9 , OUTPUT);
  pinMode (10, OUTPUT);
  pinMode (11, OUTPUT);

  Serial3.begin(9600); 
  Serial.println("ingrese letra");
  
  digitalWrite(vcc_motores,LOW); 

}

void ir_atras(){
  
    digitalWrite (direccional_delantera_derecha,LOW);
    digitalWrite (direccional_delantera_izquierda,LOW);
    digitalWrite (parking_leds,LOW);
    digitalWrite (vcc_motores,HIGH);
    digitalWrite (motor_adelante_izquierda,LOW);
    digitalWrite (motor_adelante_derecha,LOW); 
    digitalWrite (direccional_trasera_derecha,HIGH);
    digitalWrite (direccional_trasera_izquierda,HIGH);
    delay(500);
    digitalWrite (direccional_trasera_derecha,LOW);
    digitalWrite (direccional_trasera_izquierda,LOW);

}

void ir_adelante(){
  
    digitalWrite (direccional_trasera_derecha,LOW);
    digitalWrite (direccional_trasera_izquierda,LOW);
    digitalWrite (parking_leds,LOW);
    digitalWrite (vcc_motores,HIGH);
    digitalWrite (motor_adelante_izquierda,HIGH);
    digitalWrite (motor_adelante_derecha,HIGH); 
    digitalWrite (direccional_delantera_derecha,HIGH);
    digitalWrite (direccional_delantera_izquierda,HIGH);
    delay(500);
    digitalWrite (direccional_delantera_derecha,LOW);
    digitalWrite (direccional_delantera_izquierda,LOW);
}

void ir_derecha(){

    digitalWrite (direccional_trasera_derecha,LOW);
    digitalWrite (direccional_delantera_derecha,LOW);
    digitalWrite (parking_leds,LOW);
    digitalWrite (vcc_motores,HIGH);
    digitalWrite (motor_adelante_izquierda,LOW);
    digitalWrite (motor_adelante_derecha,HIGH); 
    digitalWrite (direccional_delantera_izquierda,HIGH);
    digitalWrite (direccional_trasera_izquierda,HIGH);
    delay(500);
    digitalWrite (direccional_delantera_izquierda,LOW);
    digitalWrite (direccional_trasera_izquierda,LOW);
}

void ir_izquierda(){

    digitalWrite (direccional_trasera_derecha,LOW);
    digitalWrite (direccional_delantera_derecha,LOW);
    digitalWrite (parking_leds,LOW);
    digitalWrite (vcc_motores,HIGH);
    digitalWrite (motor_adelante_izquierda,HIGH);
    digitalWrite (motor_adelante_derecha,LOW); 
    digitalWrite (direccional_delantera_derecha,HIGH);
    digitalWrite (direccional_trasera_derecha,HIGH);
    delay(500);
    digitalWrite (direccional_delantera_derecha,LOW);
    digitalWrite (direccional_trasera_derecha,LOW);
}

void freno(){
  
  digitalWrite(vcc_motores,LOW);
  
}

void hacer_comando(){
  
  digitalWrite(vcc_motores,LOW);
  if(Serial3.available()){
    val= Serial3.read();
    Serial.print("val=");
    Serial.println(val);
    }
  switch(val){
    case's':
    ir_atras();
    break;
    case'w':
    ir_adelante();
    break;
    case'a':
    ir_izquierda();
    break;
    case'd':
    ir_derecha();
    break;
}
}

void loop() {
 
  hacer_comando();
}

