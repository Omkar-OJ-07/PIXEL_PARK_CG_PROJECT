# 🎡 PIXEL PARK — Interactive Pixelated Amusement Park

An interactive 2D amusement park built using **C++, OpenGL and GLUT** as a Computer Graphics project.

PIXEL PARK combines animated amusement rides, interactive mini-games, a park overview, and fundamental computer graphics algorithms in one application.

## 🌟 Features

### 🎢 Interactive Amusement Rides
- **Magic Wheel:** Animated Ferris wheel with rotating cabins.
- **Crazy Train:** A train moving along a curved track.
- **Swinging Boat:** Pendulum-based swinging ride.

Each ride has independent controls for starting, stopping, pausing, reversing (where supported), changing speed, and resetting.

### 🎮 Mini-Games
- **Balloon Pop:** Move a launcher and shoot balloons to earn points.
- **Magnet Catch:** Control a magnet to catch objects using a magnetic field.

Both games feature timers, scoring systems, and pause/restart functionality.

### 🎨 Graphics Algorithms Implemented

| Category | Algorithms |
|---|---|
| Line Drawing | DDA, Bresenham's Line Algorithm |
| Circle Drawing | Midpoint Circle Algorithm |
| Polygon Filling | Scan-Line Polygon Fill |
| Area Filling | 4-Connected Flood Fill |
| Curves | Cubic Bezier Curves |
| Line Clipping | Cohen–Sutherland |
| Polygon Clipping | Sutherland–Hodgman |

### 🔄 2D Transformations

- Translation
- Rotation
- Scaling
- Reflection
- Shearing
- Composite transformations
- Rotation about a pivot point

Transformations are implemented using 3×3 homogeneous transformation matrices.

### ✨ Additional Features

- Day and night themes
- Animated park scenery
- Interactive menu and instructions screen
- Clipping demonstration mode
- Keyboard-based navigation
- Double-buffered rendering
- Aspect-preserving display scaling

## 🛠️ Technologies Used

- **Language:** C++
- **Graphics Library:** OpenGL
- **Windowing/Input:** GLUT / FreeGLUT
- **Compiler:** GCC / MinGW
- **IDE:** Code::Blocks
- **C++ Standard:** C++11

## 📁 Project Structure

```text
CG_PIXEL_PARK_PROJECT/
│
├── OUTPUT/
│   └── Screenshots
│
└── pixel_park/
    ├── app.cpp
    ├── app.h
    ├── balloon.cpp
    ├── balloon.h
    ├── boat.cpp
    ├── boat.h
    ├── clip.cpp
    ├── clip.h
    ├── config.h
    ├── gfx.cpp
    ├── gfx.h
    ├── magnet.cpp
    ├── magnet.h
    ├── main.cpp
    ├── park.cpp
    ├── park.h
    ├── train.cpp
    ├── train.h
    ├── transform.cpp
    ├── transform.h
    ├── ui.cpp
    ├── ui.h
    ├── wheel.cpp
    └── wheel.h
```

## 🚀 Getting Started

### Prerequisites

Before running the project, install:

1. Code::Blocks with MinGW (Windows) or GCC (Linux).
2. OpenGL development libraries.
3. GLUT or FreeGLUT development libraries.

### Running on Windows (Code::Blocks)

1. Download or clone this repository.
2. Extract the project folder.
3. Open Code::Blocks.
4. Create an **Empty Project**.
5. Add all `.cpp` files from the `pixel_park` folder.
6. Keep the corresponding header files in the same folder.
7. Set the compiler standard to C++11:

```text
-std=c++11
```

8. Configure the FreeGLUT include and library directories.
9. Add the following linker libraries in this order:

```text
freeglut
opengl32
glu32
```

10. Ensure the matching `freeglut.dll` is available beside the executable or in your system PATH.
11. Build and run.

### Running on Linux

Install the required OpenGL and GLUT development packages, then run:

```bash
g++ -std=c++11 -Wall -Wextra -pedantic \
main.cpp app.cpp transform.cpp gfx.cpp clip.cpp ui.cpp park.cpp \
wheel.cpp train.cpp boat.cpp balloon.cpp magnet.cpp \
-o pixel_park -lglut -lGL -lGLU
```

Run the application:

```bash
./pixel_park
```

## 🎮 Keyboard Controls

| Key | Action |
|---|---|
| ↑ / ↓ | Navigate menu |
| Enter | Select / Start |
| Esc | Return to menu / Exit |
| H | Toggle help |
| N | Toggle day/night |
| S | Start / Stop rides |
| P | Pause / Resume |
| A | Toggle scenery animation |
| D | Reverse direction (Wheel / Train) |
| + / - | Increase / Decrease speed |
| R | Reset |
| C | Toggle clipping laboratory |
| I | Open instructions |

### Balloon Pop
- Left / Right Arrow: Move launcher
- Space: Shoot
- Enter: Start game
- P: Pause / Resume
- R: Restart

### Magnet Catch
- Arrow Keys: Move magnet
- Space: Toggle magnetic field
- Enter: Start game
- P: Pause / Resume
- R: Restart

## 📸 Screenshots

Screenshots of the application are available in the `OUTPUT` folder.

## 🎯 Project Objective

The objective of PIXEL PARK is to demonstrate the practical application of computer graphics concepts through an interactive project rather than isolated algorithm demonstrations.

It brings together rasterization, geometric transformations, clipping, polygon filling, animation, and user interaction in a single application.

## 👨‍💻 Project Information

**Project:** PIXEL PARK — Interactive Pixelated Amusement Park  
**Domain:** Computer Graphics  
**Language:** C++  
**Academic Level:** Second-Year Computer Engineering

---

*Built as an academic Computer Graphics project to explore and implement fundamental graphics algorithms through an interactive amusement park simulation.*
