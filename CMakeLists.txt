cmake_minimum_required(VERSION 3.10.0)
project(c-mini-world VERSION 0.1.0 LANGUAGES C CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(SOURCES
    src/main.cpp
    src/game/models/Entity.cpp
    src/game/models/Base.cpp
    src/game/models/Unit.cpp
    src/game/models/World.cpp
    src/game/controller/Game.cpp
    src/render/Render.cpp
    src/config/Config.cpp
    src/input/Input.cpp
)
add_executable(c-mini-world ${SOURCES})
target_include_directories(c-mini-world PRIVATE ${PROJECT_SOURCE_DIR}/include)
