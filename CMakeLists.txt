cmake_minimum_required(VERSION 3.20)
project(nbody)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Debug)
endif()

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(raylib REQUIRED)

add_executable(nbody 
    src/main.cpp
    src/include/particle.hpp
    src/physics/particle.cpp
    src/include/constraint.hpp
    src/physics/constraint.cpp
    src/datasets/dataset_damp.cpp
    src/include/datasets/dataset_damp.hpp
    src/include/particles_master.hpp
    src/game/particles_master.cpp
    src/include/thread_pool.hpp
)

target_link_libraries(nbody PRIVATE 
    raylib 
    opengl32 
    gdi32 
    winmm
    stdc++exp
)

set_target_properties(nbody PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}"
)