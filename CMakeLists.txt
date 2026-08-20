cmake_minimum_required(VERSION 3.10.0)
project(magnum_lab VERSION 0.1.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Magnum REQUIRED
    GL
    MeshTools
    Primitives
    Shaders
    Sdl2Application
)

add_executable(magnum_lab
    main.cpp
    App.h
    App.cpp
    Cube.h
    Cube.cpp
    ColorPalette.h
    ColorPalette.cpp
    BrightnessControl.h
    BrightnessControl.cpp
)

target_link_libraries(magnum_lab PRIVATE
    Magnum::Application
    Magnum::GL
    Magnum::Magnum
    Magnum::MeshTools
    Magnum::Primitives
    Magnum::Shaders
)