# Project Overview: isPong

`isPong` is a classic Pong game built with C++ and Raylib, featuring a pink theme in honor of bullying awareness week.

## Technologies
- **Language:** C++
- **Graphics Library:** [Raylib](https://www.raylib.com/) (v6.0)
- **Platform:** Windows (x64)
- **Toolchain:** Visual Studio 2022 (v143 toolset)
- **Subsystem:** Console

## Project Structure
- `isPong.sln`: Visual Studio Solution file.
- `isPong.vcxproj`: Visual Studio Project file.
- `isPong.cpp`: Main source file containing the game logic and state machine.
- `headers/`: Contains Raylib header files.
- `lib/`: Contains `raylib.lib` for linking.

## Game Features
- **Game Modes:**
  - **Human vs Human:** Local multiplayer using `W/S` and `Up/Down` keys.
  - **Human vs Computer:** Single-player against a basic AI opponent.
- **Menu System:** Selection screen to choose game mode.
- **Theme:** Pink paddles, ball, and scores on a black background.

## Building and Running

### Prerequisites
- Visual Studio 2022 with "Desktop development with C++" workload.

### Build
```powershell
msbuild isPong.sln /p:Configuration=Debug /p:Platform=x64
```

### Run
The executable is located at `x64\Debug\isPong.exe`.
- **Left Paddle:** `W` / `S`
- **Right Paddle:** `Up` / `Down` (in PvP mode)
- **Menu:** `ESC` to return to selection screen.
