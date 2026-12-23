cmake_minimum_required(VERSION 3.20)

project(LearningOpenGL)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Assimp
include(FetchContent)

FetchContent_Declare(
    assimp
    GIT_REPOSITORY https://github.com/assimp/assimp.git
    GIT_TAG v5.4.3
)

set(ASSIMP_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(ASSIMP_BUILD_ASSIMP_TOOLS OFF CACHE BOOL "" FORCE)
set(ASSIMP_BUILD_SAMPLES OFF CACHE BOOL "" FORCE)
set(ASSIMP_WARNINGS_AS_ERRORS OFF CACHE BOOL "" FORCE)

FetchContent_MakeAvailable(assimp)

# GLFW
add_subdirectory(glfw-3.4)

# GLAD
add_library(glad
    glad/src/glad.c
)

target_include_directories(glad PUBLIC
    glad/include
)

# Our program
add_executable(LearningOpenGL
    LearningOpenGL/LearningOpenGL.cpp
)

target_include_directories(LearningOpenGL PRIVATE
    glad/include
    glfw-3.4/include
    shaderClass/include
    cameraClass/include
    imageLoader/include
    glm
)

target_link_libraries(LearningOpenGL
    glad
    glfw
    assimp
)