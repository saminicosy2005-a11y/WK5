#define PWMA 23 // Pin de velocidad (PWM)
#define AIN1 19 // Pin de dirección 1
#define AIN2 18 // Pin de dirección 2
#define STBY 5  // Pin de encendido del driver (Standby)

void setup() {
  Serial.begin(115200);

  pinMode(AIN1, OUTPUT);
  pinMode(AIN2, OUTPUT);
  pinMode(STBY, OUTPUT);

  digitalWrite(STBY, HIGH); // Activa el driver

  // Configura PWM: Pin 23, Frecuencia 5000Hz, Resolución 8 bits (0-255)
  ledcAttach(PWMA, 5000, 8); 
}

void loop() {
  // Define dirección de giro
  digitalWrite(AIN1, HIGH);
  digitalWrite(AIN2, LOW);

  int dutyList[] = {20, 40, 60, 70, 85, 100};

  for (int i = 0; i < 6; i++) {
    int dutyPercent = dutyList[i];
    // Convierte porcentaje (0-100) a valor PWM (0-255)
    int pwm = map(dutyPercent, 0, 100, 0, 255);

    ledcWrite(PWMA, pwm); // Aplica la velocidad
    Serial.printf("Velocidad: %d%%\n", dutyPercent);
    delay(3000);
  }

  ledcWrite(PWMA, 0); // Detiene el motor
  delay(3000);
}