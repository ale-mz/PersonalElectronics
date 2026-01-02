//Semaforo Bitwise Registros
// PD0 = Verde Peatonal
// PD1 = Rojo Peatonal
// PD2 = Verde Vehícular
// PD3 = Amarillo Vehícular
// PD4 = Rojo Vehícular
// PD5 = -------------------
// PD6 = Botón 1
// PD7 = Botón 2
void setup() {
  DDRD = B00011111;                                 //-Pines del 0-4 OUTPUT, Pines del 5-7 INPUT. Puerto D
  PORTD = PORTD & B00000110;                        //-Definimos los pines 1 y 2, el resto no se alteran. Usamos Set AND
  PORTD = PORTD | B00000110;                        //-El anterior resultado dispone los pines al cambio,
}                                                   //pero no han cambiado, aplicamos Set OR

void loop() {                                       
  if(PIND >= 64){                                   //-Comparamos con 64, ya que el bit menos significativo de  
    for(int i = 0; i < 6; i++){                     //los botones equivale a 64, el siguiente equivale a 128.   
      PORTD = PORTD ^ B00000110;  //Toggle XOR      
      delay(200);                                    
    }
    PORTD = PORTD & B00000000; //Set AND             
    PORTD = PORTD | B00001000; //Set OR               
    delay(1000);
     for(int i = 0; i < 4 ; i++){                    //-Se doblan las rutinas ya que el parpadeo de un led tiene 2
      PORTD = PORTD ^ B00001000; //Toggle XOR        //estados encendido-apagado. Por lo que si enciende 3 veces se 
      delay(200);                                    //colocan 6. En este caso son 2, entonces colocamos 4; así como
    }                                                //como en el caso de abajo que son 4 y 8 respectivamente.
    PORTD = PORTD & B00000000; //Set AND
    PORTD = PORTD | B00010001; //Set OR
    delay(3000);
    for(int i = 0; i < 8; i++){
      PORTD = PORTD ^ B00010001; //Toggle XOR
      delay(200);
    }
    PORTD = PORTD & B00000000; //Set AND             //-Se vuelve a la condición inicial marcada en el "void setup()"
    PORTD = PORTD | B00000110; //Set OR              //utilizando Set AND y Set OR.
  }
}
