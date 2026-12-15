cmake_minimum_required(VERSION 3.21)
project(SimuladorSO LANGUAGES CXX)

#compatibilidad para raylib
set(CMAKE_POLICY_VERSION_MINIMUM 3.5)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Configura el modo Debug por defecto si no se especifica
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Debug CACHE STRING "Tipo de compilación" FORCE)
endif()

#configuracion de raylib
include(FetchContent)

FetchContent_Declare(
    raylib
    GIT_REPOSITORY https://github.com/raysan5/raylib.git
    GIT_TAG 5.5
    GIT_SHALLOW TRUE
)

set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(raylib)

add_executable(simulador 
    src/main.cpp
    src/RoundRobin.cpp
    src/VistaSimulador.cpp
)

target_include_directories(simulador PRIVATE include)
target_link_libraries(simulador PRIVATE raylib)

# Ocultar la consola negra (solo MinGW)
if (MINGW)
    target_link_options(simulador PRIVATE -mwindows)
endif()
