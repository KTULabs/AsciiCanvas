cmake_minimum_required(VERSION 3.20)
project(ascii_tuval VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(canvas_core STATIC
    src/point.cpp
    src/canvas.cpp
    src/shape.cpp
    src/rectangle.cpp
    src/circle.cpp
    src/line.cpp
    src/text.cpp
    src/document.cpp
    src/command_parser.cpp
    src/editor.cpp
)

target_include_directories(canvas_core
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

if(MSVC)
    target_compile_options(canvas_core PUBLIC /W4)
else()
    target_compile_options(canvas_core PUBLIC -Wall -Wextra)
endif()

add_executable(ascii_tuval src/main.cpp)
target_link_libraries(ascii_tuval PRIVATE canvas_core)

enable_testing()
add_executable(canvas_tests tests/tests.cpp)
target_link_libraries(canvas_tests PRIVATE canvas_core)
add_test(NAME tum_testler COMMAND canvas_tests)
