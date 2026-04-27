# =============================================================================
# MiniWarzone — CMakeLists.txt for CLion (or any CMake-based build)
# =============================================================================
# Open in CLion: File → Open → select the MiniWarzone folder.
# CLion auto-detects this CMakeLists.txt and configures the project.
# Then click the green ▶ Run button at the top to build & run.
# =============================================================================

# Minimum CMake version. 3.10 is broadly available on every system you'll meet.
cmake_minimum_required(VERSION 3.10)

# Project name. CLion shows this in the project tree.
project(miniwz)

# Use C++17 (needed for std::make_unique, structured bindings, etc.)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)        # use strict ISO C++17, not GNU extensions

# Helpful warnings (similar to what the Makefile had)
if (MSVC)
    add_compile_options(/W4)
else()
    add_compile_options(-Wall -Wextra)
endif()

# Tell the compiler that header files can be found relative to the project root
# so we can write `#include "L1_basics/Greeter.h"` from anywhere.
include_directories(${CMAKE_SOURCE_DIR})

# --- All source files --------------------------------------------------------
# We list them explicitly. (You CAN use `file(GLOB ...)` to auto-discover,
# but CMake's official guidance is: don't, because CMake won't notice when you
# add new files. Listing them keeps regenerations correct.)
add_executable(miniwz
        main.cpp

        L1_basics/Greeter.cpp

        L2_pointers/PointerDemo.cpp

        L3_streams/StreamDemo.cpp

        L4_classes/Vehicle.cpp
        L4_classes/Car.cpp
        L4_classes/DiamondDemo.cpp

        L5_arrays/ArrayDemo.cpp

        L6_mvc/CounterMVC.cpp

        L7_polymorphism/Shape.cpp

        L8_patterns/PatternsDemo.cpp

        L9_operators/Money.cpp
        L9_operators/OperatorDemo.cpp

        L10_exceptions/ExceptionDemo.cpp

        L11_templates/TemplateDemo.cpp
)
