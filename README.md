# Mini World (C++)

Turn-based 10x10 grid simulation. Bases produce units that move and fight.

## Features

* 10x10 grid
* Base unit production
* Unit movement & combat
* Quit anytime

## Requirements

* C++17+
* CMake

## Build

```bash
mkdir build && cd build
cmake ..
cmake --build . --config Debug   # or: cmake --build .  (default is Debug)
cmake --build . --config Release
```

## Run

```bash
build/Debug/mini_world     # for Debug build
build/Release/mini_world   # for Release build
```

## Future

* GUI improvements
* Better mechanics
* AI-driven units
