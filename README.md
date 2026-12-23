# Super Mario (C++ Raylib 1:1 Rewrite)

A 1:1 C++17 + [raylib](https://www.raylib.com/) rewrite of [mx0c/super-mario-python](https://github.com/mx0c/super-mario-python).

## Controls

- **Left / Right** (or **H / L**): Move left / right
- **Space / Up / K**: Jump
- **Left Shift**: Boost
- **Esc / F5**: Pause (with blurred background)
- **Enter**: Confirm menu / pause selection
- **Left Mouse Click**: Spawn a Coin at cursor *(secret)*
- **Right Mouse Click**: Spawn a Koopa, Goomba, and Red Mushroom at cursor *(secret)*

## Assets Note

The original Python repository source dump did not include the binary sprite sheets (`img/tiles.png`, `img/characters.gif`, `img/Items.png`, `img/koopas.png`, `img/font.png`, `img/title_screen.png`) or binary audio files (`sfx/*.ogg`, `sfx/death.wav`).

Copy those files from the original `mx0c/super-mario-python` repo into `img/` and `sfx/` next to the executable (or in the repo root before building). If any asset is missing, this rewrite **gracefully falls back** to clean placeholder graphics and default Raylib text/silent audio so it will still launch and run without crashing.

## Build Locally

Requirements:
- CMake 3.20+
- C++17 compiler (MSVC 2022, MinGW-w64, GCC, or Clang)
- Internet access on first configure (CMake `FetchContent` downloads `raylib 5.5` and `nlohmann/json 3.11.3`)

```bash
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release --parallel
```

## Windows 64-bit CI Build (GitHub Actions)

Push this repository to GitHub. The workflow in `.github/workflows/build-windows.yml` builds a standalone 64-bit Windows executable (`SuperMarioRaylib.exe`) using MSVC on `windows-latest` and uploads it as the `super-mario-raylib-win64` artifact.
