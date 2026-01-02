#include <DHT.h>
#include <DHT_U.h>
  #define DHTPIN 2
  #define DHTTYPE DHT11
    DHT dht(DHTPIN,DHTTYPE);
#include <SoftwareSerial.h>
  SoftwareSerial BT1(10, 11); // RX, TX

int FotoRead;
int FotoWrite;
char data;

void setup() {
  Serial.begin(9600);
  dht.begin();

  pinMode(7, OUTPUT);
  pinMode(5, OUTPUT);

   float h = dht.readHumidity();
   float t = dht.readTemperature();
   float f = dht.readTemperature(true);

      if (isnan(h) || isnan(t) || isnan(f)) {
    Serial.println("Failed to read from DHT sensor!");
    return;
                                            }

    float hif = dht.computeHeatIndex(f, h);
    float hic = dht.computeHeatIndex(t, h, false);

    Serial.print("Temperature: ");
    Serial.print(t);
    Serial.print(" *C ");
    Serial.print(f);
    Serial.print(" *F\t");
    Serial.print("Heat index: ");
    Serial.print(hic);
    Serial.print(" *C ");
    Serial.print(hif);
    Serial.println(" *F"); 

    FotoRead = analogRead (A2);
    Serial.println(FotoRead);

    BT1.begin(9600);

}

void loop() { 

      Serial.println (data);

    if (BT1.available()){
        data = BT1.read();
        Serial.println ("ready Bluetooth");
        Serial.println (data);
          switch (data){
      case 'a':
        LOn();
          break;
      case 'b':
        VOn();
          break;
      case 'c':
        LOff();
          break;
      case 'd':
        VOff();
          break;
      }}else{
        Default();
      }
}

void Default(){

   delay(100);
   float h = dht.readHumidity();
   float t = dht.readTemperature();
   float f = dht.readTemperature(true);

      if (isnan(h) || isnan(t) || isnan(f)) {
    Serial.println("Failed to read from DHT sensor!");
    return;
                                            }

    float hif = dht.computeHeatIndex(f, h);
    float hic = dht.computeHeatIndex(t, h, false);

          Serial.print("Temperature: ");
          Serial.print(t);
          Serial.print(" *C ");
          Serial.print(f);
          Serial.print(" *F\t");
          Serial.print("Heat index: ");
          Serial.print(hic);
          Serial.print(" *C ");
          Serial.print(hif);
          Serial.println(" *F");
       
          FotoRead = analogRead (A2);
          Serial.println(FotoRead);

    if (FotoRead < 450){
      digitalWrite(5, HIGH);
        }else{
      digitalWrite(5, LOW);
                       }
    
    if (t >= 24){
      digitalWrite(7, HIGH);
      delay(10000);
      digitalWrite(7, LOW);                                    
               } 
  
    delay(100);
}

void LOn(){
    digitalWrite(5,HIGH);
}
void VOn(){
    digitalWrite(7, HIGH);
}
void LOff(){
    digitalWrite(5,LOW);
}
void VOff(){
    digitalWrite(7, LOW);
}

