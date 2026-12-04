# ESP32 Paper Shoot Camera

An open-hardware digital camera based on the ESP32-S3 microcontroller and OV2640 image sensor, featuring a custom-designed PCB, microSD storage, and USB-C connectivity.

The project explores the development of an accessible digital camera by combining embedded systems, electronic design, PCB manufacturing, and firmware development.

## Project Overview

Paper Shoot is designed around a custom electronic platform that integrates image acquisition, processing, power management, and removable storage into a compact PCB.

The final system uses an OV2640 camera module connected directly to the ESP32-S3, allowing image capture without relying on an external computer webcam.

## Main Features

- ESP32-S3-WROOM-1U-N8R8 microcontroller.
- OV2640 2 MP camera module with 3.6 mm lens.
- JPEG image capture at UXGA resolution (1600 × 1200).
- microSD card storage through SDMMC.
- Physical shutter button.
- Capture mode selection and five-second self-timer.
- LED status indicator.
- USB-C connectivity.
- Custom-designed two-layer PCB.

## Hardware Architecture

The custom PCB integrates the following functional blocks:

- Main processing unit: ESP32-S3.
- Image acquisition: OV2640 camera module.
- Storage: microSD card interface.
- Power management: TPS63001 DC-DC converter and voltage regulators.
- User interface: Physical buttons and status LED.
- External connectivity: USB-C connector.

The board was designed using Altium Designer.

## Firmware

The firmware is developed using Arduino IDE and organized into modular source files.

| File | Description |
|---|---|
| `Digital_Camera.ino` | Main application |
| `pins_config.h` | GPIO assignments and configuration |
| `camera_module.cpp/.h` | Camera initialization and image capture |
| `storage.cpp/.h` | microSD initialization and file storage |
| `controls.cpp/.h` | Button and LED management |

The initial firmware version has successfully compiled. Physical hardware validation is pending.

## Repository Structure

```text
ESP32-PaperShoot-Camera/
│
├── Documentation/
│
├── Firmware/
│   └── Digital_Camera/
│       ├── Digital_Camera.ino
│       ├── pins_config.h
│       ├── camera_module.h
│       ├── camera_module.cpp
│       ├── storage.h
│       ├── storage.cpp
│       ├── controls.h
│       └── controls.cpp
│
├── Hardware/
│
├── Images/
│
└── Manufacturing/
```

## Project Documentation

The complete technical documentation is available in the project Wiki:

- [Home](https://github.com/regicollazo03-bot/ESP32-PaperShoot-Camera/wiki/Home)
- [Project Overview](https://github.com/regicollazo03-bot/ESP32-PaperShoot-Camera/wiki/Project-Overview)
- [System Architecture](https://github.com/regicollazo03-bot/ESP32-PaperShoot-Camera/wiki/System-Architecture)
- [Hardware Design](https://github.com/regicollazo03-bot/ESP32-PaperShoot-Camera/wiki/Hardware-Design)
- [Bill of Materials and Cost](https://github.com/regicollazo03-bot/ESP32-PaperShoot-Camera/wiki/Bill-of-Materials-and-Cost)
- [Firmware](https://github.com/regicollazo03-bot/ESP32-PaperShoot-Camera/wiki/Firmware)
- [Downloads](https://github.com/regicollazo03-bot/ESP32-PaperShoot-Camera/wiki/Downloads)

## Manufacturing

Five assembled PCBs have been ordered from JLCPCB.

The documented average manufacturing and assembly cost is approximately USD 35.07 per PCB, including the allocated shipping charge and discount for the five-unit order.

Hardware integration and functional testing will be performed after the boards are received.

## Development Status

| Development Stage | Status |
|---|---|
| Project concept | Completed |
| Electronic schematic | Completed |
| PCB design | Completed |
| Component selection | Completed |
| PCB manufacturing and assembly | Ordered |
| Firmware implementation | Initial version completed |
| Firmware compilation | Successful |
| Hardware integration | Pending |
| Functional validation | Pending |

## Contributions and Future Development

Future development activities include hardware validation, camera integration, image storage testing, power consumption measurements, and improvements to the firmware.

The project documentation and design resources are intended to support further development and experimentation.

