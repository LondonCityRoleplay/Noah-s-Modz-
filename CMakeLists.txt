cmake_minimum_required(VERSION 3.16)

project(NoahsModz LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(NoahsModz
    src/main.cpp
    src/menu.cpp
    src/input.cpp
    src/controller.cpp
    src/renderer.cpp
)

target_include_directories(NoahsModz PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)

if(MSVC)
    target_compile_options(NoahsModz PRIVATE /W4)
else()
    target_compile_options(NoahsModz PRIVATE -Wall -Wextra -Wpedantic)
endif()
