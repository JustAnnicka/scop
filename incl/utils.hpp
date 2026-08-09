#pragma once
#include "functionPointerOpenGL.hpp"


//Figure out what assertions & macros are in C++
//#define ASSERT(x) if (!(x)) __debugbreak(); //This is the Microsoft vsCode identifier
#define ASSERT(x) if (!(x)) asm("int3"); //should break code on faulty line in debugger of vscode
#define GLCall(x) GLClearError();\
    x;\
    ASSERT(GLLogCall(#x, __FILE__, __LINE__))
// #x turns function into a string 


void GLClearError();
bool GLLogCall(const char *function, const char* file, int line);

