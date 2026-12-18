# ESP32-S3 MP3 Player

An embedded MP3 player built around the **ESP32-S3** using **ESP-IDF**.

The goal of this project is to create a standalone MP3 player with a responsive user interface that allows users to browse music, control playback, and interact with the device using physical buttons and a rotary encoder scroll wheel.

## ESP-IDF

The project currently uses:
- ESP-IDF v6.1
- ESP-IDF VS Code Extension v2.2

## Hardware

The prototype of the project currently uses:

- **ESP32-S3**
- Adafruit ANO Rotary Navigation Encoder
- Adafruit 160x80 0.96" TFT Display
- USB-C Breakout Board
- MicroSD Breakout Board

Initial schematic for the board: 

<img width="512" height="352" alt="ipod_pcb_schematic" src="https://github.com/user-attachments/assets/306fa96b-42fe-461c-8e55-240de92f905d" />


## Building

This project requires the ESP-IDF development environment.

Build the project:

```bash
idf.py build
```

Flash the ESP32-S3:

```bash
idf.py flash
```

Monitor serial output:

```bash
idf.py monitor
```

Build, flash, and monitor in one command:

```bash
idf.py build flash monitor
```

## Current Status & Demo

The project is currently under development.

[![Watch the demo](https://img.youtube.com/vi/GK8FiqkKn7k/0.jpg)](https://www.youtube.com/shorts/GK8FiqkKn7k)

Currently implemented:

- Functional UI w/ scroll wheel and button user inputs.


## Future Work

Planned additions include:

- LVGL graphical interface
    - Artist, Album, Settings Menu
    - Loading MP3 Details onto the menu

- SD card driver
    - SD card check 
    - Loop through SD card

- MP3 processing

- USB-C communication

- Custom PCB


## License

This project is currently intended for educational and personal development purposes.
