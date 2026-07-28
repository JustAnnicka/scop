//Defining function pointers signatures, Global Variables
#pragma once
//as well as a  helper function to fetch memory address with GLFW
#define GLFW_INCLUDE_NONE // Prevents GLFW from automatically loading system gl.h
#include <iostream>
#include <GLFW/glfw3.h>
#include <GL/gl.h>

// 1. Define the official Khronos OpenGL data types and function pointer signatures
// Not actually needed as they are in the gl.h
/* typedef unsigned int GLuint;
typedef unsigned int GLenum;
typedef int GLint;
typedef char GLchar;
typedef int GLsizei; */

typedef GLuint (APIENTRY * PFNGLCREATESHADERPROC) (GLenum type);
typedef void (APIENTRY * PFNGLSHADERSOURCEPROC) (GLuint shader, GLsizei count, const GLchar* const* string, const GLint* length);
typedef void (APIENTRY * PFNGLCOMPILESHADERPROC) (GLuint shader);

typedef void (APIENTRY * PFNGLGENBUFFERSPROC) (GLsizei n, GLuint* buffers);
typedef void (APIENTRY * PFNGLBINDBUFFERSPROC) (GLenum target, GLuint buffer);
typedef void (APIENTRY * PFNGLBUFFERDATAPROC) (GLenum target, GLsizeiptr size, const void *data, GLenum usage);

typedef void (APIENTRY * PFNGLENABLEVERTEXATTRIBARRAYPROC) (GLuint index);
typedef void (APIENTRY * PFNGLVERTEXATTRIBPOINTERPROC) (GLuint index, GLint size, GLenum type, 	GLboolean normalized,  GLsizei stride, const GLvoid * pointer);


// 2. Declare global variables to hold the function pointers
// extern = "this variable exists somewhere, but don't allocate storage here"
extern PFNGLCREATESHADERPROC glCreateShader;
extern PFNGLSHADERSOURCEPROC glShaderSource;
extern PFNGLCOMPILESHADERPROC glCompileShader;

extern PFNGLGENBUFFERSPROC glGenBuffers;
extern PFNGLBINDBUFFERSPROC glBindBuffer;
extern PFNGLBUFFERDATAPROC glBufferData;

extern PFNGLENABLEVERTEXATTRIBARRAYPROC glEnableVertexAttribArray;
extern PFNGLVERTEXATTRIBPOINTERPROC glVertexAttribPointer;

//function to fetch memory addresses
bool loadOpenGLFunctions();