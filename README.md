# Ray Casting

This is a simple implementation of 2D and 3D ray casting engine written in C using SDL3. It simulates a basic first-person view similar to games like Wolfenstein 3D by casting rays from the player’s position to detect walls and render a pseudo-3D scene. You can move around the map with WSAD keys and look around using the mouse to interact with the scene in real time.

## Demo

<img src="demo.gif" width = 300>

## Features

- 2D top-down mode
- 3D first-person mode
- Keyboard and mouse controlled
- Zoom support in 2D mode
- Multiple wall types with different colors

## Controls

- `W` / `A`/ `S` / `D` → Move player
- Mouse → Look around
- `M` → Toggle 2D / 3D mode
- Mouse Wheel (2D mode) → Zoom in/out
- `Left Ctrl` → Lock/unlock mouse

## Requirements

- SDL3 library installed on your system.
- Standard C compiler.

## How to Run

```bash
build.bat   # compile the code
.\main.exe  # run
```

Feel free to clone the repo and play with the source code.
Contributions are always welcome. If you have ideas for improvements or optimizations, feel free to open an issue or submit a pull request.
Thank you for reading.
