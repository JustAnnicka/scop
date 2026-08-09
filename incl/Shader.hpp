#pragma once

#include <fstream>
#include <sstream>
#include <iostream>

#include <exception>
#include <system_error>
#include <cerrno>      // For errno
#include <cstring> 

#include <unistd.h> //for getcwd
#include <limits.h>
#include "functionPointerOpenGL.hpp"
#include "utils.hpp"

//TO DO: Make this into a Shader class

unsigned int CompileShader(unsigned int type, const std::string& source);
unsigned int createShader(const std::string& vertexShader, const std::string& fragmentShader);