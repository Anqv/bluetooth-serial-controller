# Software Description Document

## 1. Introduction

### 1.1 Purpose

This document describes the software architecture and design of the Bluetooth Serial Controller, an Arduino sketch for controlling a Grove Chainable RGB LED via serial commands.

### 1.2 Project Structure

```
bluetooth_serial_controller/
├── bluetooth_serial_controller.ino  # Main sketch (entry point)
├── LEDController.h                  # LED controller class header
├── LEDController.cpp                # LED controller implementation
├── CommandParser.h                  # Command parser class header
└── CommandParser.cpp                # Command parser implementation
```

### 1.3 Opening the Project

1. Open Arduino IDE
2. Go to File → Open
3. Navigate to `bluetooth_serial_controller/bluetooth_serial_controller.ino`
4. The IDE will load all source files in the sketch folder

### 1.4 Scope

The application receives text commands over Serial3 (Bluetooth) and controls LED color, brightness, saturation, and animation modes.

---

## 2. System Overview

### 2.1 Hardware Platform
- Arduino MEGA 2560
- Grove Chainable RGB LED (1 LED)
- Bluetooth module (HC-05/HC-06) via Serial3

### 2.2 Software Architecture
The software follows a modular, object-oriented design with three main components:

```
bluetooth_serial_controller.ino (Main)
         |
    CommandParser (Command parsing)
         |
    LEDController (LED hardware control)
         |
    ChainableLED (Seeed Studio library)
```

---

## 3. Software Components

### 3.1 Main Sketch (`bluetooth_serial_controller.ino`)
**Responsibilities:**
- Initialize serial ports (Serial at 9600 baud, Serial3 at 38400 baud)
- Initialize LED controller
- Process incoming characters from Serial3
- Drive the animation update loop

**Key Functions:**
- `setup()` - Initialize hardware and peripherals
- `loop()` - Main event loop, process commands and animations

### 3.2 LEDController Class
**Header:** `LEDController.h`  
**Implementation:** `LEDController.cpp`

**Responsibilities:**
- Encapsulate all LED state and behavior
- Manage RGB color values
- Handle animation modes (flash, hue cycle)
- Control saturation and brightness

**Public API:**
| Method | Description |
|--------|-------------|
| `begin(clkPin, dataPin)` | Initialize ChainableLED |
| `setRGB(r, g, b)` | Set RGB color (0-255) |
| `getRed()`, `getGreen()`, `getBlue()` | Get current RGB values |
| `setOn(bool)` | Turn LED on/off |
| `isOn()` | Check LED state |
| `setFlashMode(bool)` | Enable/disable flash mode |
| `isFlashing()` | Check flash mode |
| `setHueMode(bool)` | Enable/disable hue cycle |
| `isHueCycling()` | Check hue mode |
| `setSpeed(unsigned long)` | Set animation speed (0-10000ms) |
| `getSpeed()` | Get animation speed |
| `setSaturation(float)` | Set saturation (0.0-1.0) |
| `getSaturation()` | Get saturation |
| `setBrightness(float)` | Set brightness (0.0-1.0) |
| `getBrightness()` | Get brightness |
| `setRandomColor()` | Set random RGB color |
| `update()` | Update animation state (call in loop) |
| `printStatus()` | Print current state to Serial |

**Internal State:**
- `m_red`, `m_green`, `m_blue` - Current RGB values
- `m_on` - LED on/off state
- `m_flashMode` - Flash animation enabled
- `m_hueMode` - Hue cycle animation enabled
- `m_speed` - Animation speed in milliseconds
- `m_saturation` - HSB saturation (0.0-1.0)
- `m_brightness` - HSB brightness (0.0-1.0)
- `m_hue` - Current hue value (0.0-1.0)
- `m_lastUpdate` - Last animation update timestamp

### 3.3 CommandParser Class
**Header:** `CommandParser.h`  
**Implementation:** `CommandParser.cpp`

**Responsibilities:**
- Parse incoming serial characters
- Build command buffer
- Interpret command strings
- Execute commands on LEDController

**Public API:**
| Method | Description |
|--------|-------------|
| `processChar(char)` | Process incoming character, returns true if command complete |
| `execute(LEDController&)` | Execute parsed command on LED controller |

**Supported Commands:**
| Command | Syntax | Description |
|---------|--------|-------------|
| Set red | `rXXX` | Set red to XXX (0-255) |
| Set green | `gXXX` | Set green to XXX (0-255) |
| Set blue | `bXXX` | Set blue to XXX (0-255) |
| Set RGB | `rXXX gYYY bZZZ` | Set all three values |
| Random | `rnd` | Set random color |
| On | `on` | Turn LED on |
| Off | `off` | Turn LED off |
| Flash | `flash` | Enable flash mode |
| Steady | `steady` | Disable flash mode |
| Hue | `hue` | Enable hue cycle |
| Hue off | `hue_off` | Disable hue cycle |
| Speed | `speed XXX` | Set animation speed (0-10000ms) |
| Saturation | `sat X.X` | Set saturation (0.0-1.0) |
| Brightness | `bright X.X` | Set brightness (0.0-1.0) |

**Command Termination:**
- Newline (`\n`, `\r`)
- Space (` `) - allows multi-part commands like `r100 g200 b50`

---

## 4. Data Flow

### 4.1 Command Processing Flow
```
Serial3 (Bluetooth)
    ↓
CommandParser::processChar()
    ↓ (on command complete)
CommandParser::execute()
    ↓
LEDController methods
    ↓
LEDController::printStatus()
    ↓
Serial (debug output)
```

### 4.2 Animation Flow
```
loop() → LEDController::update() → Animation logic → ChainableLED library
```

---

## 5. Animation Modes

### 5.1 Flash Mode
- Toggles between selected color and off
- Speed controlled by `speed` command
- Period = speed / 2 (on and off phases)

### 5.2 Hue Cycle Mode
- Continuously cycles through hue values
- Saturation and brightness controlled by `sat` and `bright`
- Speed controlled by `speed` command

---

## 6. External Dependencies

### 6.1 Libraries
| Library | Source | Purpose |
|---------|--------|---------|
| ChainableLED | Seeed Studio | Hardware control of Grove LED |

### 6.2 Arduino Core
- Arduino.h - Basic Arduino functions
- Stream - Serial communication

---

## 7. Serial Communication

### 7.1 Input (Serial3 - 38400 baud)
Text commands terminated by newline or space.

### 7.2 Output (Serial - 9600 baud)
Status string format:
```
rXXX gYYY bZZZ on=true/false flash=true/false hue=true/false speed=XXX sat=X.X bright=X.X
```

---

## 8. Error Handling

- Invalid color values: constrained to 0-255
- Invalid saturation/brightness: constrained to 0.0-1.0
- Invalid speed: constrained to 0-10000
- Unknown commands: silently ignored
- Commands are case-sensitive