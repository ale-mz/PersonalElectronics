   const int pot = 0;
   const int led = 3;
   float brillo;
   float intensidad;
   float voltage;
   
void setup() {

  pinMode (led, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  
  brillo = analogRead (pot)/4 ;
  analogWrite(led,brillo);
  voltage =(brillo)*5/255;
  intensidad = (brillo)* 0.00625 /255;
  Serial.print("brillo=");
  Serial.println(brillo);
  Serial.print("voltage=");
  Serial.println(voltage);
  Serial.print("intensidad=");
  Serial.println(intensidad,DEC);
  delay (300);
}

