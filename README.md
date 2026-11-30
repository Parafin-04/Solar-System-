[README.md](https://github.com/user-attachments/files/35624483/README.md)
# Solar System Simulation (C++ / OpenGL GLUT)

A beginner-friendly 3D animation of the Solar System built with C++ and GLUT in Code::Blocks.

<!-- Add a screenshot of your running window as docs/screenshot.png, then uncomment: -->
<!-- ![Screenshot](docs/screenshot.png) -->

## Features
- Sun at the center with 8 planets on orbit rings
- Each planet has its own size, color and orbital speed
- Earth has an orbiting Moon
- Smooth real-time animation using `glutTimerFunc`
- Resizable window with perspective projection

## Requirements
- Code::Blocks with MinGW (or any C++ compiler)
- GLUT / freeglut

## How to run
1. Open Code::Blocks and create a new **GLUT project**.
2. Replace the content of `main.cpp` with `src/solar_system.cpp`.
3. Build and run with **F9**.

Linux alternative:
```bash
sudo apt install freeglut3-dev
g++ src/solar_system.cpp -o solar_system -lGL -lGLU -lglut
./solar_system
```

## Concepts used
| Function | Purpose |
|---|---|
| `glutSolidSphere` | Draw the Sun, planets and Moon |
| `glRotatef` + `glTranslatef` | Make a planet orbit the Sun |
| `glPushMatrix` / `glPopMatrix` | Keep each planet's transform separate |
| `gluLookAt` | Place the camera |
| `gluPerspective` | 3D perspective view |
| `glutTimerFunc` | Animation loop |

## Ideas to extend
- Saturn's rings
- Planet name labels
- Keyboard controls to speed up / slow down orbits
- Lighting and textures

## License
MIT
