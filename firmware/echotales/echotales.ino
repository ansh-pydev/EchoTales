#include "SoftwareSerial.h"
#include "DFRobotDFPlayerMini.h"

static const uint8_t PIN_MP3_TX = 2; 
static const uint8_t PIN_MP3_RX = 3;

SoftwareSerial softwareSerial(PIN_MP3_RX, PIN_MP3_TX);
DFRobotDFPlayerMini MP3player;
 
#include <SPI.h>
#include <MFRC522.h>
 
#define SS_PIN 10
#define RST_PIN 9
MFRC522 mfrc522(SS_PIN, RST_PIN);   // Create MFRC522 instance.
 
void setup() 
{
  Serial.begin(9600);   // Initiate a serial communication
  SPI.begin();      // Initiate  SPI bus
  mfrc522.PCD_Init();   // Initiate MFRC522
  Serial.println("Approximate your card to the reader...");
  Serial.println();
  softwareSerial.begin(9600);
  if (MP3player.begin(softwareSerial))
  {
  Serial.println("MP3 Player ready");
  }
  else
  {
  Serial.println("MP3 Player NOT READY");
  }
  MP3player.volume(15);
  delay(500);

}
  


void loop() 
{
  // Look for new cards
  if ( ! mfrc522.PICC_IsNewCardPresent()) 
  {
    return;
  }
  // Select one of the cards
  if ( ! mfrc522.PICC_ReadCardSerial()) 
  {
    return;
  }
  //Show UID on serial monitor
  Serial.print("UID tag :");
  String content= "";
  byte letter;
  for (byte i = 0; i < mfrc522.uid.size; i++) 
  {
     Serial.print(mfrc522.uid.uidByte[i] < 0x10 ? " 0" : " ");
     Serial.print(mfrc522.uid.uidByte[i], HEX);
     content.concat(String(mfrc522.uid.uidByte[i] < 0x10 ? " 0" : " "));
     content.concat(String(mfrc522.uid.uidByte[i], HEX));
  }
  Serial.println();
  Serial.print("Message : ");
  content.toUpperCase();
  if (content.substring(1) == "53 A3 16 14") //change here the UID of the card/cards that you want to give access
  {
    Serial.println("Authorized access");
    Serial.println();
    MP3player.play(5);
    delay(3000);
  }
 
 else if (content.substring(1) == "AB D8 1B 2F")   {
    Serial.println(" Authorized access");
    MP3player.play(1);
    delay(3000);
  }
  else if (content.substring(1) == "55 A3 97 3F")   {
    Serial.println(" Authorized access");
    MP3player.play(2);
    delay(3000);
  }
  else if (content.substring(1) == "A3 C5 5C 2D")   {
    Serial.println(" Authorized access");
    MP3player.play(3);
    delay(3000);
  }
  else if (content.substring(1) == "AA A6 1B 2F")   {
    Serial.println(" Authorized access");
    MP3player.play(4);
    delay(3000);
  }
 else   {
    Serial.println(" Authorized denied");
    delay(3000);
  }
}