#include <SPI.h>
#include <nRF24L01.h>
#include <RF24.h>
// NRF pins (same as your code)
// NRF pins (same as your code)
#define CE_PIN 9
#define CSN_PIN 8

RF24 radio(CE_PIN, CSN_PIN);
const byte address[6] = "00001";

// Buttons
#define FWD 2
#define BWD 3
#define LEFT 4
#define RIGHT 5

void setup() {
  Serial.begin(9600);

  pinMode(FWD, INPUT_PULLUP);
  pinMode(BWD, INPUT_PULLUP);
  pinMode(LEFT, INPUT_PULLUP);
  pinMode(RIGHT, INPUT_PULLUP);

  radio.begin();
  radio.openWritingPipe(address);
  radio.setPALevel(RF24_PA_LOW);
  radio.stopListening();
}

void loop() {

  char command = 'S'; // default stop

  if (!digitalRead(FWD)) command = 'F';
  else if (!digitalRead(BWD)) command = 'B';
  else if (!digitalRead(LEFT)) command = 'L';
  else if (!digitalRead(RIGHT)) command = 'R';

  radio.write(&command, sizeof(command));

  Serial.print("Sent: ");
  Serial.println(command);

  delay(100);
}
