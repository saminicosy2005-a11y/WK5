#include <OneWire.h>
#include <DallasTemperature.h>

#define PIN_TEMP 4 // Pin de datos del sensor (DS18B20)

OneWire oneWire(PIN_TEMP);
DallasTemperature sensores(&oneWire);

void setup() {
  Serial.begin(115200);
  sensores.begin(); // Inicializa el sensor
}

void loop() {
  sensores.requestTemperatures(); // Solicita lectura a los sensores

  // Recorre todos los sensores conectados al mismo pin
  for (int i = 0; i < sensores.getDeviceCount(); i++) {
    float temp = sensores.getTempCByIndex(i); // Obtiene temperatura en °C
    
    Serial.print("Sensor "); Serial.print(i + 1);
    Serial.print(": "); Serial.print(temp); Serial.println(" °C");
  }

  delay(1000); // Pausa de 1 segundo
}