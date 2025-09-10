cmake_minimum_required(VERSION 4.1.1)
project(c-mini-world VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(SHARED_SOURCES
    src/game/models/Entity.cpp
    src/game/models/Base.cpp
    src/game/models/Unit.cpp
    src/game/models/World.cpp
    src/game/controller/Game.cpp
    src/render/Render.cpp
    src/config/Config.cpp
    src/input/Input.cpp
)

set(CONSOLE_SOURCES
    src/main.cpp
)

set(GUI_SOURCES
    src/winmain.cpp
    src/gui/Callback.cpp
    src/gui/Window.cpp
)

set(INCLUDES ${PROJECT_SOURCE_DIR}/include)

add_executable(c-mini-world ${CONSOLE_SOURCES} ${SHARED_SOURCES})
target_include_directories(c-mini-world PRIVATE ${INCLUDES})


add_executable(c-mini-world-gui-win ${GUI_SOURCES} ${SHARED_SOURCES})
target_include_directories(c-mini-world-gui-win PRIVATE ${INCLUDES})
target_link_libraries(c-mini-world-gui-win PRIVATE dwmapi comctl32)
set_target_properties(c-mini-world-gui-win PROPERTIES WIN32_EXECUTABLE TRUE)
