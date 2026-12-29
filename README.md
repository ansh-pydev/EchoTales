# EchoTales: Tactile-Audio Storytelling with RFID

A screen-free storytelling prototype for children with visual impairment.
Placing a 3D-printed tactile tile on the reader plays an audio clip.

This is a student prototype from the Department of ECE, Dayananda Sagar Academy
of Technology and Management (DSATM), Bengaluru.

![EchoTales device](images/device-top.jpg)

The device has three reader positions. The published sketch runs one of them.

## How this code works
An Arduino UNO reads a tag's UID with an MFRC522 reader, matches it against a
list in the sketch, and tells a DFPlayer Mini which track to play.
The sketch in this repository drives **one reader** and knows **five tags**.

## Wiring (from the pin numbers in the sketch)
| Module | Module pin | Arduino UNO |
|---|---|---|
| MFRC522 | SDA (SS) | D10 |
| MFRC522 | SCK | D13 |
| MFRC522 | MOSI | D11 |
| MFRC522 | MISO | D12 |
| MFRC522 | RST | D9 |
| MFRC522 | 3.3V | 3.3V (not 5V) |
| MFRC522 | GND | GND |
| DFPlayer Mini | TX | D3 |
| DFPlayer Mini | RX | D2 (a 1 kΩ series resistor is recommended) |
| DFPlayer Mini | VCC / GND | 5V / GND |
| DFPlayer Mini | SPK_1, SPK_2 | Speaker |

## Libraries
Install from the Arduino IDE Library Manager: `MFRC522` and `DFRobotDFPlayerMini`.
`SPI` and `SoftwareSerial` come with the IDE.

## Run it
1. Copy your audio files to a FAT32 microSD card, one at a time, in order
   (`0001.mp3` to `0005.mp3`). `play(n)` follows the order files were copied.
2. Open `firmware/echotales/echotales.ino` and upload it to the UNO.
3. Open the Serial Monitor at 9600 baud and tap a tag to see its UID.
4. Replace the UIDs in the sketch with your own.

## Photos
| Front | Inside | Tile designs |
|---|---|---|
| ![Front](images/device-front.jpg) | ![Inside](images/inside.jpg) | ![Tiles](images/tile-designs.jpg) |

## Three-reader design diagram
This diagram shows the full three-reader design. Its pin assignments differ from
the published sketch, so wire from the table above when using this code.

![Circuit diagram](images/circuit-diagram-3-readers.jpg)

Paper: [EchoTales_Paper.pdf](EchoTales_Paper.pdf)

## Limitations
Technical prototype. It has not been formally evaluated for usability,
accessibility or learning outcomes.

## Team
Aneesh Renu, Bharath R, Isha S K, Manasa C R
Guidance: Dr. Roopa R Kulkarni, Dr. Mandar Jatkar
