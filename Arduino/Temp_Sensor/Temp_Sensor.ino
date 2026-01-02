
 int receptor = 0;
 float celsius ;
 int value ;
 float milivolts ;

void setup() {
}

void loop() {
  value = analogRead (receptor);
  milivolts = (value/1023.0)*5000;
  celsius = (milivolts/10);
  Serial.begin (9600);
  Serial.print (celsius);
  Serial.println (" C");
  delay (1000);
  
}
