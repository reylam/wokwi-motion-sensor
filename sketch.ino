#include <DHT.h>
//definisikan pinout
#define LDR_PIN 34
#define PIR_PIN 27
#define DHT_PIN 15
#define DHTTYPE DHT22
#define LED_BUILTIN 2

DHT dht(DHT_PIN, DHTTYPE); // inisialisasi DHT

void setup() {
  Serial.begin(115200);         //Inisialisasi Serial
  pinMode(PIR_PIN, INPUT);      //PIR as a INPUT
  pinMode(LED_BUILTIN, OUTPUT); //LED as a OUTPUT
  dht.begin();                  //DHT as a INPUT
}

unsigned long previousMillis = 0;
int interval = 2000; // 200 ms = 2 detik

void loop() {
  unsigned long currentMillis = millis();
  if (currentMillis - previousMillis >= interval) {
    previousMillis = currentMillis;

    int lightValue = analogRead(LDR_PIN);
    int motionValue = digitalRead(PIR_PIN);
    float temp = dht.readTemperature();
    float hum = dht.readHumidity();

    Serial.print("[");                  // [
    Serial.print(currentMillis / 1000); // [2
    Serial.print("s] Light: ");         // [2s] Light: 
    Serial.print(lightValue);           // [2s] Light: 500
    Serial.print(" | Motion: ");        // [2s] Light: 500 | Motion: 
    Serial.print(motionValue);          // [2s] Light: 500 | Motion: 1
    Serial.print(" | Temp: ");          // [2s] Light: 500 | Motion: 1 | Temp: 
    Serial.print(temp);                 // [2s] Light: 500 | Motion: 1 | Temp: 50
    Serial.print("°C | Humidity: ");    // [2s] Light: 500 | Motion: 1 | Temp: 50°C | Humidity: 
    Serial.print(hum);                  // [2s] Light: 500 | Motion: 1 | Temp: 50°C | Humidity: 55
    Serial.println("%");                // [2s] Light: 500 | Motion: 1 | Temp: 50°C | Humidity: 55%

    if (lightValue < 400) Serial.println("⚠️ Low Light Detected!");
    if (motionValue == HIGH) {
      Serial.println("⚠️ Motion Detected!");
      digitalWrite(LED_BUILTIN, HIGH);
    } else {
      digitalWrite(LED_BUILTIN, LOW);
    }
    if (temp > 30) Serial.println("⚠️ High Temperature!");

    Serial.println(); 
  }
}
