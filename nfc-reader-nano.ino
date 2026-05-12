/**
 * NFC Reader for Arduino Nano
 * 
 * Hardware:
 * - Arduino Nano (ATmega328P)
 * - RFID-RC522 Module
 * - Red LED (D2)
 * - Green LED (D3)
 * 
 * Dependencies:
 * - MFRC522 library by Miguel Balboa
 */

#include <SPI.h>
#include <MFRC522.h>

// Pin Definitions
#define RST_PIN         9          // Reset pin for RC522
#define SS_PIN          10         // Slave Select pin for RC522
#define RED_LED_PIN     2          // Red LED pin
#define GREEN_LED_PIN   3          // Green LED pin

// Create MFRC522 instance
MFRC522 mfrc522(SS_PIN, RST_PIN);

void setup() {
  // Initialize Serial communication
  Serial.begin(9600);
  while (!Serial); // Wait for serial port to connect (needed for native USB boards)

  // Initialize SPI bus
  SPI.begin();

  // Initialize MFRC522
  mfrc522.PCD_Init();

  // Initialize LED pins
  pinMode(RED_LED_PIN, OUTPUT);
  pinMode(GREEN_LED_PIN, OUTPUT);

  // Visual feedback: briefly turn on both LEDs
  digitalWrite(RED_LED_PIN, HIGH);
  digitalWrite(GREEN_LED_PIN, HIGH);
  delay(500);
  digitalWrite(RED_LED_PIN, LOW);
  digitalWrite(GREEN_LED_PIN, LOW);

  Serial.println(F("NFC Reader Initialized."));
  Serial.println(F("Scan an RFID tag..."));
}

void loop() {
  // Reset the loop if no new card present on the sensor/reader.
  // This saves the entire process when idle.
  if (!mfrc522.PICC_IsNewCardPresent()) {
    return;
  }

  // Select one of the cards
  if (!mfrc522.PICC_ReadCardSerial()) {
    return;
  }

  // A card was detected and read successfully
  digitalWrite(GREEN_LED_PIN, HIGH); // Success indicator

  // Dump the ID to Serial
  Serial.print(F("Card UID:"));
  dump_byte_array(mfrc522.uid.uidByte, mfrc522.uid.size);
  Serial.println();

  // Dump some extra info (optional, helps identifying tag type)
  MFRC522::PICC_Type piccType = mfrc522.PICC_GetType(mfrc522.uid.sak);
  Serial.print(F("PICC type: "));
  Serial.println(mfrc522.PICC_GetTypeName(piccType));

  // Halt PICC
  mfrc522.PICC_HaltA();
  // Stop encryption on PCD
  mfrc522.PCD_StopCrypto1();

  delay(500); // Debounce / Visual feedback delay
  digitalWrite(GREEN_LED_PIN, LOW);
}

/**
 * Helper routine to dump a byte array as hex values to Serial.
 */
void dump_byte_array(byte *buffer, byte bufferSize) {
  for (byte i = 0; i < bufferSize; i++) {
    Serial.print(buffer[i] < 0x10 ? " 0" : " ");
    Serial.print(buffer[i], HEX);
  }
}
