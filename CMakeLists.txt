# git clone https://github.com/glfw/glfw.git --recurse-submodules
# git clone 

# Create directories:
#   - external
#   - build

cmake_minimum_required(VERSION 3.0.0)
project(OpenGL VERSION 0.0.0)
cmake_policy(SET CMP0072 NEW) #define which version of lib we are using if more than one is available (CHECK if current setup is what i want)

#Find built-in system OpenGL Package
find_package(OpenGL REQUIRED)

add_executable(OpenGL 
    src/main.cpp 
    #incl/functionPointerOpenGL.hpp
    src/functionPointerOpenGL.cpp
)
#Allows to only include the filename for headers rather than the full path
#PRIVATE because currently only one targe. If we create a librate it would either be PUBLIC/INTERFACE
target_include_directories(OpenGL PRIVATE incl) 

target_link_libraries(OpenGL 
    glfw 
    OpenGL::GL)
