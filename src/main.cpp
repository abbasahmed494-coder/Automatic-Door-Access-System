
#include <SPI.h>
#include <MFRC522.h>
#include <Servo.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// RFID pins
#define SS_PIN 10
#define RST_PIN 9

// Output pins
#define SERVO_PIN 6
#define GREEN_LED 3
#define RED_LED 4
#define BUZZER 5

// RFID and LCD objects
MFRC522 rfid(SS_PIN, RST_PIN);
Servo doorServo;
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Door settings
const int LOCKED_ANGLE = 0;
const int UNLOCKED_ANGLE = 90;
const unsigned long UNLOCK_DURATION = 5000;

bool doorUnlocked = false;
unsigned long unlockTime = 0;

// Replace this example UID with your own card UID
byte authorizedUID[][4] = {
  //{0xDE, 0xAD, 0xBE, 0xEF}
  {0x01, 0x02, 0x03, 0x04}
};

const byte numberOfCards = 1;

// Compare scanned UID with authorized UIDs
bool checkAccess(byte *scannedUID, byte uidSize) {

  if (uidSize != 4) {
    return false;
  }

  for (byte card = 0; card < numberOfCards; card++) {

    bool match = true;

    for (byte i = 0; i < 4; i++) {
      if (scannedUID[i] != authorizedUID[card][i]) {
        match = false;
        break;
      }
    }

    if (match) {
      return true;
    }
  }

  return false;
}

// Unlock the door
void unlockDoor() {

  doorServo.write(UNLOCKED_ANGLE);
  doorUnlocked = true;
  unlockTime = millis();

  digitalWrite(GREEN_LED, HIGH);
  digitalWrite(RED_LED, LOW);

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("ACCESS GRANTED");
  lcd.setCursor(0, 1);
  lcd.print("Door Unlocked");

  tone(BUZZER, 1500, 200);

  Serial.println("Access Granted");
}

// Reject unauthorized card
void denyAccess() {

  digitalWrite(RED_LED, HIGH);
  digitalWrite(GREEN_LED, LOW);

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("ACCESS DENIED");
  lcd.setCursor(0, 1);
  lcd.print("Invalid Card");

  tone(BUZZER, 500, 700);

  Serial.println("Access Denied");

  delay(1000);

  digitalWrite(RED_LED, LOW);

  lcd.clear();
  lcd.print("Scan Your Card");
}

// Lock the door
void lockDoor() {

  doorServo.write(LOCKED_ANGLE);
  doorUnlocked = false;

  digitalWrite(GREEN_LED, LOW);
  digitalWrite(RED_LED, LOW);

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("DOOR LOCKED");
  lcd.setCursor(0, 1);
  lcd.print("Scan Your Card");

  Serial.println("Door Locked");
}

void setup() {

  Serial.begin(9600);

  SPI.begin();
  rfid.PCD_Init();

  doorServo.attach(SERVO_PIN);
  doorServo.write(LOCKED_ANGLE);

  pinMode(GREEN_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);
  pinMode(BUZZER, OUTPUT);

  digitalWrite(GREEN_LED, LOW);
  digitalWrite(RED_LED, LOW);

  lcd.init();
  lcd.backlight();

  lcd.setCursor(0, 0);
  lcd.print("DOOR ACCESS");
  lcd.setCursor(0, 1);
  lcd.print("System Ready");

  Serial.println("Automatic Door Access System Ready");

  delay(2000);

  lcd.clear();
  lcd.print("Scan Your Card");
}

void loop() {

  // Automatically lock after 5 seconds
  if (doorUnlocked &&
      millis() - unlockTime >= UNLOCK_DURATION) {

    lockDoor();
  }

  // Check for a new RFID card
  if (!rfid.PICC_IsNewCardPresent()) {
    return;
  }

  if (!rfid.PICC_ReadCardSerial()) {
    return;
  }

  // Display scanned UID in Serial Monitor
  Serial.print("Card UID: ");

  for (byte i = 0; i < rfid.uid.size; i++) {

    Serial.print(rfid.uid.uidByte[i] < 0x10 ? " 0" : " ");
    Serial.print(rfid.uid.uidByte[i], HEX);
  }

  Serial.println();

  // Check authorization
  if (checkAccess(rfid.uid.uidByte, rfid.uid.size)) {
    unlockDoor();
  } else {
    denyAccess();
  }

  // Finish RFID communication
  rfid.PICC_HaltA();
  rfid.PCD_StopCrypto1();
}
