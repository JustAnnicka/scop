# git clone https://github.com/glfw/glfw.git --recurse-submodules
# git clone 

# Create directories:
#   - external
#   - build

cmake_minimum_required(VERSION 3.0.0)
project(Scop VERSION 0.0.0)
cmake_policy(SET CMP0072 NEW) #define which version of lib we are using if more than one is available (CHECK if current setup is what i want)

#Find built-in system OpenGL Package
find_package(OpenGL REQUIRED)
# Ensure the library path is known to CMake.
find_package(glfw3 CONFIG QUIET) 
if(NOT glfw3_FOUND)
    # Fallback if CONFIG mode fails (e.g., manual install)
    find_library(GLFW_LIB glfw NAMES glfw3 glfw)
    if(NOT GLFW_LIB)
        message(FATAL_ERROR "GLFW library not found")
    endif()
endif()

add_executable(Scop 
    src/main.cpp 
    src/functionPointerOpenGL.cpp
    src/Shader.cpp
    src/utils.cpp
)

#PRIVATE because currently only one target. If we create a library it would either be PUBLIC/INTERFACE
target_include_directories(Scop PRIVATE incl)

# Link libraries safely
if(TARGET glfw)
    target_link_libraries(Scop PRIVATE glfw OpenGL::GL)
else()
    target_link_libraries(Scop PRIVATE ${GLFW_LIB} OpenGL::GL)
endif()

#target_link_libraries(Scop 
#    glfw 
#    OpenGL::GL)

# Explicitly ensure Debug symbols and no optimization for __debugbreak reliability
if(CMAKE_BUILD_TYPE STREQUAL "Debug")
    if(MSVC)
        target_compile_options(Scop PRIVATE /Zi /Od)
    else()
        target_compile_options(Scop PRIVATE -g -O0)
    endif()
endif()
