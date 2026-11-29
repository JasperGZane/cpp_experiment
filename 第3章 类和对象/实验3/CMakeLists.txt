# ============================================================
#  Chapter 3 - Classes and Objects : CMake build script
#  (an alternative to build_all.bat, works on Windows / Linux / macOS)
#
#  Usage:
#      mkdir build && cd build
#      cmake ..                       # add -G "Visual Studio 17 2022" -A x64 if needed
#      cmake --build . --config Release
#
#  Four independent executables, one per sub-task:
#      Date         - Task 1, class Date
#      Triangle     - Task 2, class Triangle
#      MyArrayDemo  - Task 3, class MyArray (three source files)
#      Point        - Task 4, class Point
# ============================================================
cmake_minimum_required(VERSION 3.10)
project(OOP_Chapter3_ClassesAndObjects LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(Date        task1_Date/Date.cpp)
add_executable(Triangle    task2_Triangle/Triangle.cpp)
add_executable(MyArrayDemo task3_MyArray/main.cpp task3_MyArray/MyArray.cpp)
add_executable(Point       task4_Point/Point.cpp)

set(ALL_TARGETS Date Triangle MyArrayDemo Point)

if (MSVC)
    # /utf-8 : the source files are UTF-8 encoded (with BOM)
    foreach (t ${ALL_TARGETS})
        target_compile_options(${t} PRIVATE /utf-8 /W4)
    endforeach()
else()
    foreach (t ${ALL_TARGETS})
        target_compile_options(${t} PRIVATE -Wall -Wextra)
    endforeach()
endif()
