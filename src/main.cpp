#include <Arduino.h>
#include <SPI.h>
#include <RF24.h>
#include <Servo.h>

// Настройка пинов
#define CE_PIN    9
#define CSN_PIN   10
#define PIR_PIN   2
#define LASER_PIN 3
#define SERVO_X   5
#define SERVO_Y   6

RF24 radio(CE_PIN, CSN_PIN);
Servo axisX;
Servo axisY;

void setup() {
  Serial.begin(115200);
  while (!Serial);
  
  pinMode(PIR_PIN, INPUT);
  pinMode(LASER_PIN, OUTPUT);
  
  // Инициализация сервоприводов
  axisX.attach(SERVO_X);
  axisY.attach(SERVO_Y);
  
  // Ставим сервы в центральное положение (90 градусов)
  axisX.write(90);
  axisY.write(90);

  Serial.println("--- Старт тестирования камеры ---");
  
  // 1. Тест радиомодуля
  if (radio.begin()) {
    Serial.println("Радио: NRF24L01 готов.");
  } else {
    Serial.println("Радио: ОШИБКА инициализации NRF24L01!");
  }

  // 2. Тест лазера
  Serial.println("Лазер: Тестовое включение на 3 секунды...");
  digitalWrite(LASER_PIN, HIGH);
  delay(3000);
  digitalWrite(LASER_PIN, LOW);
  Serial.println("Лазер: Выключен.");
}

void loop() {
  // Считываем состояние датчика движения
  bool motionDetected = digitalRead(PIR_PIN);
  
  if (motionDetected) {
    Serial.println("ДВИЖЕНИЕ ОБНАРУЖЕНО! Включаю лазер, навожу оси.");
    digitalWrite(LASER_PIN, HIGH); // Включаем лазер
    
    // Имитация сканирования/наведения лазера
    axisX.write(60);
    axisY.write(120);
    delay(500);
    axisX.write(120);
    axisY.write(60);
    delay(500);
  } else {
    // Если движения нет — выключаем лазер и возвращаем сервы в центр
    digitalWrite(LASER_PIN, LOW);
    axisX.write(90);
    axisY.write(90);
  }
  
  delay(200); // Небольшая задержка для стабильности симуляции
}
