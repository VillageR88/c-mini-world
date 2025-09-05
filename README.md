# Mini World (C/C++)

Turn-based 10x10 grid simulation. Bases produce units that move and fight.

## Features

* 10x10 grid
* Base unit production
* Unit movement & combat
* Quit anytime

## Requirements

* C/C++17+
* CMake

## Build & Run

```bash
mkdir build && cd build
cmake ..
cmake --build .
./mini_world
```

### Windows (VSCode / CMake)

* Open `CMakeLists.txt` in VSCode and click **Build**.
* Executable will be in `build/Debug/mini_world.exe`.
* Run it via terminal or double-click the `.exe`.

Or simply open the `CMakeLists.txt` file in VSCode and click **Build** in the GUI.

## Future

* GUI
* Better mechanics
* AI-driven units
