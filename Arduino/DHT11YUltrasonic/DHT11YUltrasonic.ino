
#include <NewPing.h>
  #define TRIGGER_PIN 12
  #define ECHO_PIN 11
  #define MAX_DISTANCE 200
    NewPing sonar(TRIGGER_PIN, ECHO_PIN, MAX_DISTANCE);


#include "DHT.h"
  #define DHTPIN 2
  #define DHTTYPE DHT11
    DHT dht(DHTPIN, DHTTYPE);

void setup() {

  Serial.begin(9600);
  dht.begin();

}

void loop() {

  delay(1000);
    int uS = sonar.ping_median();
      Serial.print("Distancia: ");
      Serial.print(uS / US_ROUNDTRIP_CM);
      Serial.println("cm");

  delay(1000);
    float h = dht.readHumidity();
    float t = dht.readTemperature();
    float f = dht.readTemperature(true);

  if (isnan(h) || isnan(t) || isnan(f)) {
    Serial.println("Error obteniendo los datos del sensor DHT11");
    return;
}
    float hif = dht.computeHeatIndex(f, h);
    float hic = dht.computeHeatIndex(t, h, false);

    Serial.print("Humedad: ");
      Serial.print(h);
    Serial.print(" %\t");
    Serial.print("Temperatura: ");
      Serial.print(t);
    Serial.print(" *C ");
      Serial.print(f);
    Serial.print(" *F\t");
    Serial.print("Índice de calor: ");
      Serial.print(hic);
    Serial.print(" *C ");
      Serial.print(hif);
    Serial.println(" *F");
  
}






