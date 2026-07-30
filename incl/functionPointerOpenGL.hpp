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

typedef GLuint (APIENTRY * PFNGLCREATEPROGRAMPROC) (void);
typedef void (APIENTRY * PFNGLLINKPROGRAMPROC) (GLuint program);
typedef void (APIENTRY * PFNGLVALIDATEPROGRAMPROC) (GLuint program);
typedef void (APIENTRY * PFNGLUSEPROGRAMPROC) (GLuint program);
typedef void (APIENTRY * PFNGLDELETEROGRAMPROC) (GLuint program);

typedef GLuint (APIENTRY * PFNGLCREATESHADERPROC) (GLenum type);
typedef void (APIENTRY * PFNGLSHADERSOURCEPROC) (GLuint shader, GLsizei count, const GLchar* const* string, const GLint* length);
typedef void (APIENTRY * PFNGLCOMPILESHADERPROC) (GLuint shader);
typedef void (APIENTRY * PFNGLATTACHSHADERPROC) (GLuint program, GLuint shader);
typedef void (APIENTRY * PFNGLDELETESHADERPROC) (GLuint shader);
typedef void (APIENTRY * PFNGLGETSHADERIVPROC) (GLuint shader, GLenum pname, GLint *params);
typedef void (APIENTRY * PFNGLGETSHADERINFOLOGPROC) (GLuint shader, GLsizei maxLength, GLsizei *length, GLchar *infoLog);

typedef void (APIENTRY * PFNGLGENBUFFERSPROC) (GLsizei n, GLuint* buffers);
typedef void (APIENTRY * PFNGLBINDBUFFERSPROC) (GLenum target, GLuint buffer);
typedef void (APIENTRY * PFNGLBUFFERDATAPROC) (GLenum target, GLsizeiptr size, const void *data, GLenum usage);

typedef void (APIENTRY * PFNGLENABLEVERTEXATTRIBARRAYPROC) (GLuint index);
typedef void (APIENTRY * PFNGLVERTEXATTRIBPOINTERPROC) (GLuint index, GLint size, GLenum type, 	GLboolean normalized,  GLsizei stride, const GLvoid * pointer);


// 2. Declare global variables to hold the function pointers
// extern = "this variable exists somewhere, but don't allocate storage here"
extern PFNGLCREATEPROGRAMPROC glCreateProgram; //Creates a program object
extern PFNGLLINKPROGRAMPROC glLinkProgram; //Links a program object
extern PFNGLVALIDATEPROGRAMPROC glValidateProgram; //Validates a program object. Checks whether the executables contained in program can execute given the current OpenGL state
extern PFNGLUSEPROGRAMPROC glUseProgram; //Installs a program object as part of current rendering state
extern PFNGLDELETEROGRAMPROC glDeleteProgram; //frees the memory and invalidates the name associated with the program object specified by program. 

extern PFNGLCREATESHADERPROC glCreateShader; // Creates a shader object
extern PFNGLSHADERSOURCEPROC glShaderSource; // Replaces the source code in a shader object
extern PFNGLCOMPILESHADERPROC glCompileShader; // Compiles a shader object
extern PFNGLATTACHSHADERPROC glAttachShader; // Attaches a shader object to a program object
extern PFNGLDELETESHADERPROC glDeleteShader; // Deletes a shader object. Frees the memory and invalidates the name associated with the shader object.
extern PFNGLGETSHADERIVPROC glGetShaderiv; // glGetShader returns in params the value of a parameter for a specific shader object. (TYPE, DELETE_STATUS, COMPILE_STATUS, INFO_LOG_LENGTH, SOURCE_LENGTH)
extern PFNGLGETSHADERINFOLOGPROC glGetShaderInfoLog; //  Returns the information log for a shader object

extern PFNGLGENBUFFERSPROC glGenBuffers; //generate buffer object names
extern PFNGLBINDBUFFERSPROC glBindBuffer; //bind a named buffer object
extern PFNGLBUFFERDATAPROC glBufferData; //creates and initializes a buffer object's data store

extern PFNGLENABLEVERTEXATTRIBARRAYPROC glEnableVertexAttribArray; //Enable or disable a generic vertex attribute array
extern PFNGLVERTEXATTRIBPOINTERPROC glVertexAttribPointer; // define an array of generic vertex attribute data

//function to fetch memory addresses
bool loadOpenGLFunctions();