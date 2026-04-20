#include <Arduino.h>

#define POT_PIN   34
#define SERVO_PIN 25

#define PWM_CH    0
#define PWM_FREQ  50
#define PWM_RES   16

#define DUTY_MIN  1638   // 0.5 ms
#define DUTY_MAX  8192   // 2.5 ms

uint32_t duty;
int potValue;
float angle;

uint32_t angleToDuty(float angle) {
  angle = constrain(angle, 0, 180);
  return map(angle, 0, 180, DUTY_MIN, DUTY_MAX);
}

void setup() {
  Serial.begin(115200);

  pinMode(POT_PIN, INPUT);

  ledcSetup(PWM_CH, PWM_FREQ, PWM_RES);
  ledcAttachPin(SERVO_PIN, PWM_CH);
}

void loop() {
  // Đọc biến trở (ESP32 ADC: 0–4095)
  potValue = analogRead(POT_PIN);

  // Map sang góc servo
  angle = map(potValue, 0, 4095, 0, 180);

  // Xuất PWM
  duty = angleToDuty(angle);
  ledcWrite(PWM_CH, duty);

  // Debug
  Serial.print("ADC: "); Serial.print(potValue);
  Serial.print(" | Angle: "); Serial.println(angle);

  delay(20);
}
