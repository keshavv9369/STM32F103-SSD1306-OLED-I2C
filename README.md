<div align="center">

# STM32F103 SSD1306 OLED Driver (I2C)

**A from-scratch SSD1306 driver for a 0.96" I2C OLED display — built by reading the register-level command set directly, no external display library used**

[![MCU](https://img.shields.io/badge/MCU-STM32F103C8T6-03234B?style=flat-square&logo=stmicroelectronics&logoColor=white)](https://www.st.com/en/microcontrollers-microprocessors/stm32f103c8.html)
[![Display](https://img.shields.io/badge/Display-SSD1306%200.96%22%20OLED-informational?style=flat-square)](#)
[![Interface](https://img.shields.io/badge/Interface-I2C-informational?style=flat-square)](#)
[![IDE](https://img.shields.io/badge/IDE-STM32CubeIDE-03234B?style=flat-square)](#)
[![Language](https://img.shields.io/badge/Language-C-A8B9CC?style=flat-square&logo=c&logoColor=white)](#)

</div>

---

## Overview

A self-written driver for the **SSD1306** 0.96" OLED display over **I2C**, built for
the **STM32F103C8T6**. The controller's command set and behavior were worked out
directly from its register-level commands — no pre-built display/graphics library
was used.

The test project (`OLED_Hello_print`) does exactly what its name suggests: renders
the text **"Hello, Keshav Verma"** on the screen to prove the driver — font
rendering, addressing, and buffer handling — all work end to end.

## How It Works

### Display memory model
The SSD1306 organizes its 128×64 pixel display into **8 pages × 128 columns**.
Each byte written covers **8 vertically stacked pixels** in one column of one page —
so the entire screen is represented by a **1024-byte** in-memory framebuffer
(`8 pages × 128 columns = 1024 bytes`). All drawing happens into this buffer first;
nothing appears on the physical screen until the buffer is pushed out over I2C.

### Font rendering — 5×7 bitmap table
Characters are drawn from a custom **5×7 bitmap font table** covering the standard
printable ASCII set (uppercase, lowercase, digits, punctuation, space). Each
character is stored as **5 bytes**, one per column, with **7 of the 8 bits** in each
byte used to form the character's vertical pixel pattern.

To print a character, the driver:
1. Looks up the character's position/index in the ASCII table.
2. Uses that index to locate its 5-byte bitmap entry.
3. Walks through those 5 bytes one at a time, writing each into the framebuffer
   at the current page/column position, advancing the column pointer after each byte.

### Driver API

| Function | Purpose |
|---|---|
| **Set Cursor / Set Pointer** | Positions the current draw location in **page + column** coordinates (not row/column pixel addressing) |
| **Move Pointer** | Advances the pointer through the framebuffer as characters are drawn |
| **Update Display** | Pushes the in-memory 1024-byte buffer out to the physical display over I2C, one bit/byte at a time |
| **Clear Display** | Writes `0x00` across the entire 1024-byte buffer, then calls Update Display to blank the screen |

### I2C command variants — v1 / v2 / v3
SSD1306 commands sent over I2C don't all carry the same number of parameter bytes.
The driver defines three command helpers based on how many bytes follow the control
byte:

| Variant | Payload length | Use case |
|---|---|---|
| **Command v1** | 1 byte | Simple commands with no parameters |
| **Command v2** | 2 bytes | Commands taking a single parameter byte |
| **Command v3** | 3 bytes | Commands taking two parameter bytes |

Every command still starts with the required I2C control/register byte before the
command opcode itself — v1/v2/v3 only describe how many additional parameter bytes
follow it.

## Hardware

| Item | Detail |
|---|---|
| MCU | STM32F103C8T6 ("Blue Pill") |
| Display | SSD1306, 0.96" OLED, 128×64, I2C |
| Framebuffer | 1024 bytes (8 pages × 128 columns) |
| Font | Custom 5×7 bitmap, full printable ASCII |
| Debug probe | ST-Link (SWD) |

## Project Structure

```
.
├── Core/                        # Application code: SSD1306 driver, font table, main.c
├── Drivers/                     # STM32 HAL / CMSIS device drivers
├── Debug/                       # Build output (STM32CubeIDE)
├── OLED_Hello_print.ioc         # STM32CubeMX peripheral configuration
├── STM32F103C8TX_FLASH.ld       # Linker script
└── .project / .cproject / .mxproject   # STM32CubeIDE project files
```

## Getting Started

### Requirements
- [STM32CubeIDE](https://www.st.com/en/development-tools/stm32cubeide.html)
- STM32F103C8T6 board + ST-Link programmer
- A 0.96" SSD1306 I2C OLED display

### Build & Flash

```
1. Clone the repo and open it in STM32CubeIDE
2. Build the project
3. Flash over SWD via ST-Link
4. Wire the OLED's SDA/SCL to the board's I2C pins
5. Reset the board
```

On reset, the display should clear and print **"Hello, Keshav Verma"** — confirming
the framebuffer, font table, addressing, and I2C command path are all working.

## Roadmap

- [ ] Document exact I2C pin mapping and clock speed
- [ ] Add scrolling / multi-line text support
- [ ] Add basic shape-drawing primitives (line, rectangle) on top of the existing buffer
