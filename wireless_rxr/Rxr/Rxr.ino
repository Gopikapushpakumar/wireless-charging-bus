#include <SPI.h>
#include <nRF24L01.h>
#include <RF24.h>
#include <SoftwareSerial.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// NRF
RF24 radio(9, 8); // CE, CSN (match your TX code)
const byte address[6] = "00001";

// Bluetooth
SoftwareSerial BT(2, 3); // RX, TX

// LCD
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Motor pins
int IN1 = 4;
int IN2 = 5;
int IN3 = 6;
int IN4 = 7;

// Battery + charging
int batteryPin = A0;
int chargePin = 8;

char cmd = 'S';

void setup() {
  Serial.begin(9600);
  BT.begin(9600);

  // Motors
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  pinMode(chargePin, INPUT);

  // LCD
  lcd.init();
  lcd.backlight();

  // NRF
  radio.begin();
  radio.openReadingPipe(0, address);
  radio.setPALevel(RF24_PA_LOW);
  radio.startListening();
}

void loop() {

  // 🔵 Bluetooth priority
  if (BT.available()) {
    cmd = BT.read();
  }
  // 🟢 NRF fallback
  else if (radio.available()) {
    radio.read(&cmd, sizeof(cmd));
  }

  // 🚗 MOTOR CONTROL
  switch (cmd) {
    case 'F':
      digitalWrite(IN1, HIGH); digitalWrite(IN2, LOW);
      digitalWrite(IN3, HIGH); digitalWrite(IN4, LOW);
      lcd.setCursor(0, 0); lcd.print("Forward  ");
      break;

    case 'B':
      digitalWrite(IN1, LOW); digitalWrite(IN2, HIGH);
      digitalWrite(IN3, LOW); digitalWrite(IN4, HIGH);
      lcd.setCursor(0, 0); lcd.print("Backward ");
      break;

    case 'L':
      digitalWrite(IN1, LOW); digitalWrite(IN2, LOW);
      digitalWrite(IN3, HIGH); digitalWrite(IN4, LOW);
      lcd.setCursor(0, 0); lcd.print("Left     ");
      break;

    case 'R':
      digitalWrite(IN1, HIGH); digitalWrite(IN2, LOW);
      digitalWrite(IN3, LOW); digitalWrite(IN4, LOW);
      lcd.setCursor(0, 0); lcd.print("Right    ");
      break;

    default:
      digitalWrite(IN1, LOW); digitalWrite(IN2, LOW);
      digitalWrite(IN3, LOW); digitalWrite(IN4, LOW);
      lcd.setCursor(0, 0); lcd.print("Stop     ");
      break;
  }

  // 🔋 BATTERY CALCULATION
  int raw = analogRead(batteryPin);
  float voltage = raw * (5.0 / 1023.0) * 2; // voltage divider

  int percent = map(voltage * 100, 600, 840, 0, 100);
  percent = constrain(percent, 0, 100);

  // ⚡ CHARGING STATUS
  int charging = digitalRead(chargePin);

  // 📺 LCD LINE 2
  lcd.setCursor(0, 1);
  lcd.print("Bat:");
  lcd.print(percent);
  lcd.print("% ");

  if (charging) lcd.print("CHG");
  else lcd.print("   ");

  delay(200);
}