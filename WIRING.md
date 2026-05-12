# Wiring Guide: Arduino Nano & RFID-RC522

This guide describes how to connect the RFID-RC522 module and indicator LEDs to an Arduino Nano (ATmega328P).

## RC522 to Arduino Nano

| RC522 Pin | Arduino Nano Pin | Note |
| :--- | :--- | :--- |
| **VCC** | **3.3V** | **CRITICAL: Do not use 5V** |
| **RST** | **D9** | Reset |
| **GND** | **GND** | Ground |
| **MISO** | **D12** | SPI Master In Slave Out |
| **MOSI** | **D11** | SPI Master Out Slave In |
| **SCK** | **D13** | SPI Clock (**Hardware SPI requirement**) |
| **SDA (SS)** | **D10** | Slave Select |

### Note on D11 vs D13
While some clone diagrams might be confusing, for **ATmega328P hardware SPI**:
- **D13** is the **SCK** (Serial Clock) pin.
- **D11** is the **MOSI** (Master Out Slave In) pin.

The provided code uses hardware SPI for maximum reliability and speed. Please ensure the RC522 **SCK** pin is connected to **D13**.

## LEDs to Arduino Nano

| Component | Pin | Note |
| :--- | :--- | :--- |
| **Red LED** (Anode) | **D2** | Use a 220Ω - 1kΩ resistor in series |
| **Green LED** (Anode) | **D3** | Use a 220Ω - 1kΩ resistor in series |
| **Common Cathode** | **GND** | Connect short legs of both LEDs to GND |

## Software Requirements
1. Install the **MFRC522** library by Miguel Balboa via the Arduino Library Manager.
2. Set the Serial Monitor to **9600 baud**.
