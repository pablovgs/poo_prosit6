cmake_minimum_required(VERSION 3.16)
project(Prosit6Calculatrice LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(calculatrice
    src/Outils.cpp
    src/Calculatrice.cpp
    src/main.cpp
)

target_include_directories(calculatrice PRIVATE include)
