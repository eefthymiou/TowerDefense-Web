# Tower Defense

A university course project for Graphics and Virtual Reality, implemented in
C++17 with OpenGL. The game renders a 3D battlefield with towers, aircraft,
animated robots, lighting, shadows, and particle effects.

![image](assets/image0.png)

## Requirements

- CMake 3.13 or newer
- A C++17 compiler
- A graphics driver that supports OpenGL 3.3
- TBB development files on macOS and Linux (required by the CMake project)

The repository vendors GLFW, GLEW, GLM, Assimp, Dear ImGui, SOIL, and tinyxml2
under `external/`; CMake builds the compiled dependencies from there.

On macOS with Homebrew, install the main system dependencies with:

```sh
brew install cmake tbb
```

On Linux, install CMake, a C++ compiler, TBB and OpenGL development packages,
plus the X11 development packages required by GLFW.

## Build for the browser

The browser build uses Emscripten and WebGL 2. Install and activate the
Emscripten SDK, then load its environment in the terminal:

```sh
brew install python@3.12
export EMSDK_PYTHON="$(brew --prefix python@3.12)/bin/python3.12"
"$EMSDK_PYTHON" --version
./emsdk install latest
./emsdk activate latest
source ./emsdk_env.sh
```

From the repository root, configure and build a separate web target:

```sh
emcmake cmake -S . -B build-web -DCMAKE_BUILD_TYPE=Release
cmake --build build-web --parallel
```

The generated site is in `build-web/web/` (`index.html` and its JavaScript,
WebAssembly, and asset files). Serve that directory over HTTP to test it
locally; opening the HTML file directly is not supported:

```sh
cd build-web/web
python3 -m http.server 8000
```

In the browser build, the mouse cursor stays visible; keep it over the canvas
while using mouse-look controls.

To publish the game, upload the complete contents of `build-web/web/` to a
static web host. The web build uses optimized copies of the required textures
under `web/assets/Textures/`; the original desktop assets are unchanged.

## Build

Run these commands from the repository root:

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release --parallel
```

The executable is placed in `source_code/` as `source_code` (macOS/Linux) or
`source_code.exe` (Windows).

## Run

The game loads shaders, models, and textures using paths relative to the
`source_code/` directory. Run it with that directory as the working directory:

**macOS / Linux**

```sh
cd source_code
./source_code
```

**Windows PowerShell**

```powershell
Set-Location source_code
.\source_code.exe
```

The window opens at 1024×768 and can be resized. The viewport and camera aspect
ratio adjust to the current framebuffer size.

## Controls

| Input | Action |
| --- | --- |
| Mouse | Look around |
| W / A / S / D | Move the camera |
| E / Q | Move the camera vertically |
| Up / Down arrows | Zoom in / out |
| P | Pause / resume |
| Z | Toggle shadows |
| Escape | Exit |

## Project layout

- `source_code/` — application entry point and game loop
- `common/` — camera, models, animation, lighting, and gameplay code
- `shaders/` — GLSL shaders
- `OBJ_files/`, `Textures/` — game models and textures
- `external/` — bundled third-party libraries
