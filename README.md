# 🎰 THE GAMBLER PUNCH BOARD

**Created by DIY Elektronics**

<img width="1280" height="720" alt="2026-11-28_15-12-55" src="https://github.com/user-attachments/assets/b03ecab9-eb69-4cea-9d98-a3e3bd50eea4" />


A modern ESP32 recreation of the old-fashioned punch boards found in gas stations and general stores during the 1930s.

This project brings the classic punch-board game to a 2.8-inch touchscreen display. Pick a numbered hole, try your luck, and keep playing until you find the jackpot!

## 🎯 Features

- 10 numbered punch holes
- Randomly selected jackpot on every new game
- Touchscreen hole selection
- Losing-hole detection
- Animated-style winning and losing messages
- NEW GAME reset button
- Standalone operation — no Wi-Fi or internet required
- Vintage-inspired game design

## 🔧 Hardware

- ESP32-32E development board
- 2.8-inch ILI9341 TFT display
- XPT2046 resistive touchscreen
- USB power connection

## 💻 Software

Developed using:

- Visual Studio Code
- PlatformIO
- Arduino framework
- TFT_eSPI library
- XPT2046_Touchscreen library

## 🎮 How to Play

1. Power on the ESP32.
2. The game randomly selects one jackpot hole.
3. Touch any of the ten numbered holes.
4. If you select a losing hole, you'll see SORRY! TRY AGAIN!
5. Keep selecting unopened holes until you find the jackpot.
6. Find the winning hole and you'll see JACKPOT! YOU WON!
7. Press NEW GAME to start another round.

## 🚀 Installation

1. Download or clone this repository.
2. Open the project folder in Visual Studio Code.
3. Open the project using PlatformIO.
4. Allow PlatformIO to install the required libraries.
5. Connect your ESP32 using USB.
6. Build and upload the firmware.

## 📺 Hardware Configuration

The project uses a 2.8-inch ESP32-32E display board.

Touchscreen connections:

| Signal | GPIO |
|---|---:|
| Touch CS | 33 |
| Touch IRQ | 36 |
| Touch CLK | 25 |
| Touch MISO | 39 |
| Touch MOSI | 32 |

Display backlight: GPIO 21.

The TFT display uses the HSPI port.

## 👨‍🔧 Project Creator

**DIY Elektronics**

Created as part of the DIY Elektronics ESP32 experimental electronics projects.

Support future projects:

☕ https://ko-fi.com/diyelektronics

---

*Built for fun, inspired by the classic punch boards of the past, and powered by the ESP32!*
