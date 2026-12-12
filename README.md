# Smart Irrigation System

An automated irrigation system built with Arduino Mega 2560 that monitors soil moisture levels and controls water pumps and solenoid valves to maintain optimal soil hydration across multiple irrigation zones.

## 🌱 Features

- **Dual-Zone Irrigation Control**: Manages two independent irrigation zones
- **Real-time Moisture Monitoring**: Continuously monitors soil moisture using analog sensors
- **Automated Water Management**: Automatically starts/stops pump and opens/closes valves based on soil conditions
- **Energy Efficient**: Smart pump control - only runs when irrigation is needed
- **Serial Monitoring**: Real-time status updates via serial communication
- **Configurable Thresholds**: Customizable moisture thresholds for each zone

## 🔧 Hardware Components

- **Microcontroller**: Arduino Mega 2560
- **Moisture Sensors**: 2x Analog soil moisture sensors
- **Water Pump**: 1x Water pump with relay control
- **Solenoid Valves**: 2x Solenoid valves for zone control
- **Relays**: 3x Relay modules (active LOW configuration)

## 📋 Pin Configuration

| Component | Pin | Description |
|-----------|-----|-------------|
| Moisture Sensor 1 | A1 | Analog input for Zone 1 soil moisture |
| Moisture Sensor 2 | A2 | Analog input for Zone 2 soil moisture |
| Pump Relay | 26 | Digital output for pump control |
| Solenoid Valve 1 | 27 | Digital output for Zone 1 valve |
| Solenoid Valve 2 | 28 | Digital output for Zone 2 valve |

## ⚙️ System Parameters

- **Moisture Threshold Zone 1**: 300 (adjustable)
- **Moisture Threshold Zone 2**: 350 (adjustable)
- **Serial Communication**: 9600 baud rate
- **Relay Logic**: Active LOW (relay activated with LOW signal)

## 🚀 Getting Started

### Prerequisites

- [PlatformIO](https://platformio.org/) or Arduino IDE
- Arduino Mega 2560
- Required hardware components (see Hardware Components section)

### Installation

1. **Clone the repository**:
   ```bash
   git clone <repository-url>
   cd Smart_Irrigation_System
   ```

2. **Open in PlatformIO**:
   - Open PlatformIO IDE
   - Select "Open Project" and navigate to the project folder

3. **Build and Upload**:
   ```bash
   # Using PlatformIO CLI
   pio run --target upload
   ```
   
   Or use the PlatformIO IDE build and upload buttons.

### Circuit Assembly

1. Connect moisture sensors to analog pins A1 and A2
2. Connect relay modules to digital pins 26, 27, and 28
3. Wire the pump and solenoid valves through their respective relays
4. Ensure proper power supply for all components
5. Refer to the schematic diagrams in the `Schematic_Diagram/` folder

## 📊 Usage

### Serial Monitor

Connect to the serial monitor at 9600 baud rate to view:
- Current moisture levels for both zones
- Pump and valve status changes
- System initialization messages

### Operation Flow

1. **System Initialization**: All relays are set to OFF state
2. **Continuous Monitoring**: Moisture levels are read every loop cycle
3. **Zone 1 Control**: 
   - If moisture < 300: Start pump + Open valve 1
   - If moisture ≥ 300: Close valve 1
4. **Zone 2 Control**:
   - If moisture < 350: Start pump + Open valve 2  
   - If moisture ≥ 350: Close valve 2
5. **Energy Saving**: Pump automatically stops when no zones need watering

## 🔧 Customization

### Adjusting Moisture Thresholds

Edit the values in [include/main.h](include/main.h):

```cpp
#define Moisture_Threshold_1 300 // Threshold for Zone 1
#define Moisture_Threshold_2 350 // Threshold for Zone 2
```

### Adding More Zones

1. Define new sensor and relay pins in [include/main.h](include/main.h)
2. Add corresponding logic in [src/main.cpp](src/main.cpp)
3. Update the pin configuration table above

## 📁 Project Structure

```
Smart_Irrigation_System/
├── include/
│   └── main.h              # Pin definitions and global variables
├── src/
│   └── main.cpp           # Main application logic
├── Schematic_Diagram/     # Circuit diagrams and schematics

## Firmware Releases

Every push to `main` updates the rolling prerelease `main-latest`. Version tags matching `v*` create a tagged GitHub release.

```bash
git tag v1.0.0
git push origin v1.0.0
```

Each build provides `.elf`, `.hex`, and `.bin` firmware assets.


**Author:** Hossam Mamdouh
Embedded Systems Engineer