cmake_minimum_required(VERSION 3.10)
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

add_executable(tests_calculatrice
    src/Outils.cpp
    src/Calculatrice.cpp
    tests/tests.cpp
)
target_include_directories(tests_calculatrice PRIVATE include)

enable_testing()
add_test(NAME TestsCalculatrice COMMAND tests_calculatrice)
