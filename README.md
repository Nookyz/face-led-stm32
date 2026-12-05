# OpenCV_STM32

Face detection on a PC webcam controls an LED on an STM32 board.
Face in frame: the LED is on. No face: the LED turns off (after a 0.5 s delay, so it does not flicker).

```
Logitech C310 -> OpenCV (YuNet) -> COM port (CP2102) -> STM32F401 -> LED on PB0
```

## Overview

| Part  | What it does                                         | Folder  |
|-------|------------------------------------------------------|---------|
| PC    | Captures video, detects faces, sends a byte over COM | `src/`  |
| STM32 | Receives a byte over UART, switches the LED          | `firmware/`|

## Requirements

- Windows, Visual Studio (MSBuild), CMake 3.20+
- OpenCV 5.1.0 (`x64/vc16` build), default path `C:/opencv_x64/opencv/build`
- Webcam (tested with Logitech C310)
- STM32F401CC board (Black Pill), ST-Link, CP2102 USB-UART adapter
- VS Code with the PlatformIO extension (for flashing)

## Build and run (PC side)

```powershell
cmake -S . -B build
cmake --build build --config Release
.\build\Release\OpenCV_STM32.exe
```

Run from the project root: the model path `models/...` is relative.
Exit: press ESC in the video window, or close the window with the X button.

After each build, CMake copies the following next to the EXE:
- `opencv_world510.dll`
- `opencv_videoio_msmf510_64.dll` (MSMF backend plugin)
- `models/face_detection_yunet_2023mar.onnx`

If OpenCV is installed elsewhere, edit the paths in the `add_custom_command` blocks in `CMakeLists.txt`.

## Flashing the STM32

1. In VS Code, open the `firmware/` folder (File, Open Folder).
2. Connect the ST-Link, then press Build and Upload.

Framework: Arduino (STM32duino), board `blackpill_f401cc`, upload protocol `stlink`.

## Wiring

| Signal         | From                  | To                                |
|----------------|-----------------------|-----------------------------------|
| LED            | PB0                   | 220-330 ohm resistor, LED, GND    |
| Board UART RX  | CP2102 adapter TX     | PA10                              |
| Board UART TX  | CP2102 adapter RX     | PA9                               |
| Ground         | CP2102 GND            | Board GND                         |

Do not connect 5V from the CP2102 to the board. The board is powered by the ST-Link or its own USB port.

## Configuration

All PC-side settings are in `src/app/Config.hpp`:
- COM port (`kSerialPort`, default `COM3`) and baud rate (115200);
- camera index, backend (MSMF), resolution 1280x720, 30 FPS;
- detector thresholds and detection frame size (640x360);
- LED turn-off delay (500 ms).

To find the port number, run in PowerShell: `[System.IO.Ports.SerialPort]::GetPortNames()`

## Protocol

The PC sends one byte every 200 ms (heartbeat) and immediately on every state change:

| Byte  | Action  |
|-------|---------|
| `'1'` | LED on  |
| `'0'` | LED off |

If the firmware receives no valid byte for 1 second, it turns the LED off (PC program crashed, cable unplugged).
The PC side also sends `'0'` at startup and on exit.

## Project structure

```
CMakeLists.txt
models/             YuNet model (.onnx)
src/
  main.cpp          main loop
  app/Config.hpp    settings
  vision/           Camera, FaceDetector
  comm/             SerialPort
  logic/            LedState (turn-off delay)
firmware/              PlatformIO project (firmware)
```

## Known issues

- The DirectShow backend gives about 10 FPS at 1280x720 (YUY2 format), so MSMF is used instead (about 30 FPS, the limit of the C310).
- If the COM port is held by another program (Serial Monitor, a leftover instance of this program), the program prints `Cannot open ... Running without STM32.`

## Commits

Conventional Commits: `feat`, `fix`, `refactor`, `build`, `docs`, `chore`; scopes `pc`, `stm32`. One commit = one logical change.