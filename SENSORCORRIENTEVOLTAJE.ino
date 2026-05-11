#include <Wire.h>
#include <Adafruit_INA219.h>

Adafruit_INA219 ina219;

void setup() {
  Serial.begin(115200);
  
  // Inicia I2C en pines 21(SDA) y 22(SCL)
  Wire.begin(21, 22);

  // Verifica conexión con el sensor
  if (!ina219.begin()) {
    Serial.println("Error: INA219 no encontrado");
    while (1);
  }
}

void loop() {
  // Lectura de datos y conversión a unidades básicas (V, A, W)
  float v = ina219.getBusVoltage_V();
  float c = ina219.getCurrent_mA() / 1000.0;
  float p = ina219.getPower_mW() / 1000.0;

  // Impresión de resultados
  Serial.print("V: "); Serial.print(v); Serial.print("V | ");
  Serial.print("I: "); Serial.print(c, 3); Serial.print("A | ");
  Serial.print("P: "); Serial.print(p, 3); Serial.println("W");

  delay(1000); // Pausa de 1 segundo
}