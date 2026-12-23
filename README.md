# ESP32-S3 Bit-Banged SPI (Master and Slave on One Board)

SPI master and slave written by hand in C (ESP-IDF) by toggling GPIO pins, without the SPI driver. Both run on a single ESP32-S3, joined by four jumper wires.

## Hardware

- ESP32-S3 board
- 4 jumper wires

## Wiring

| Signal | Master pin | Slave pin |
|---|---|---|
| SCK | GPIO 12 | GPIO 4 |
| MOSI | GPIO 13 | GPIO 5 |
| MISO | GPIO 11 | GPIO 6 |
| CS | GPIO 10 | GPIO 7 |

## How it works

SPI mode 0 (CPOL = 0, CPHA = 0), one byte, highest bit first.

1. The master selects the slave using CS (active LOW).
2. The slave checks its CS pin.
3. For each of the 8 bits, both sides put their bit on the line, then read the other side's bit when the clock goes HIGH.
4. The clock returns LOW and the next bit follows.

Data moves in both directions at the same time (full duplex).

## Build and flash

`main/CMakeLists.txt` must require `esp_driver_gpio`.

```bash
idf.py set-target esp32s3
idf.py build
idf.py flash monitor
```

## Test

The master sends 165 and the slave sends 90. Expected result:

```
slave_got = 165
master_got = 90
```

## Limitations

- Master and slave are run by the same program, so the slave does not work independently of the master.
- Transfers one byte at a time.
- Only SPI mode 0.

## What I learned

- The four SPI signals: SCK, MOSI, MISO, CS
- CPOL, CPHA and the four SPI modes
- Sending and receiving a byte using shifts and OR
