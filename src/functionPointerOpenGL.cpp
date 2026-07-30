#include "functionPointerOpenGL.hpp"

PFNGLCREATEPROGRAMPROC glCreateProgram = nullptr;
PFNGLLINKPROGRAMPROC glLinkProgram = nullptr;
PFNGLVALIDATEPROGRAMPROC glValidateProgram = nullptr;
PFNGLUSEPROGRAMPROC glUseProgram = nullptr;
PFNGLDELETEROGRAMPROC glDeleteProgram = nullptr;

PFNGLCREATESHADERPROC glCreateShader = nullptr;
PFNGLSHADERSOURCEPROC glShaderSource = nullptr;
PFNGLCOMPILESHADERPROC glCompileShader = nullptr;
PFNGLATTACHSHADERPROC glAttachShader = nullptr;
PFNGLDELETESHADERPROC glDeleteShader = nullptr;
PFNGLGETSHADERIVPROC glGetShaderiv = nullptr;
PFNGLGETSHADERINFOLOGPROC glGetShaderInfoLog = nullptr;

PFNGLCREATEBUFFERSPROC glGenBuffers = nullptr;
PFNGLBINDBUFFERSPROC glBindBuffer = nullptr;
PFNGLBUFFERDATAPROC glBufferData = nullptr;

PFNGLENABLEVERTEXATTRIBARRAYPROC glEnableVertexAttribArray = nullptr;
PFNGLVERTEXATTRIBPOINTERPROC glVertexAttribPointer = nullptr;

//helper function to manually fetch the memory addresses
bool loadOpenGLFunctions() {
    //Program
    glCreateProgram  = (PFNGLCREATEPROGRAMPROC)glfwGetProcAddress("glCreateProgram");
    glLinkProgram  = (PFNGLLINKPROGRAMPROC)glfwGetProcAddress("glLinkProgram");
    glValidateProgram  = (PFNGLVALIDATEPROGRAMPROC)glfwGetProcAddress("glValidateProgram");
    glUseProgram  = (PFNGLUSEPROGRAMPROC)glfwGetProcAddress("glUseProgram");
    glDeleteProgram  = (PFNGLDELETEROGRAMPROC)glfwGetProcAddress("glDeleteProgram");
    
    //Shaders
    glCreateShader  = (PFNGLCREATESHADERPROC)glfwGetProcAddress("glCreateShader");
    glShaderSource  = (PFNGLSHADERSOURCEPROC)glfwGetProcAddress("glShaderSource");
    glCompileShader = (PFNGLCOMPILESHADERPROC)glfwGetProcAddress("glCompileShader");
    glAttachShader = (PFNGLATTACHSHADERPROC)glfwGetProcAddress("glAttachShader");
    glDeleteShader = (PFNGLDELETESHADERPROC)glfwGetProcAddress("glDeleteShader");
    glGetShaderiv = (PFNGLGETSHADERIVPROC)glfwGetProcAddress("glGetShaderiv");
    glGetShaderInfoLog = (PFNGLGETSHADERINFOLOGPROC)glfwGetProcAddress("glGetShaderInfoLog");

    //Buffers
    glGenBuffers = (PFNGLGENBUFFERSPROC)glfwGetProcAddress("glGenBuffers");
    glBindBuffer = (PFNGLBINDBUFFERPROC)glfwGetProcAddress("glBindBuffer");
    glBufferData = (PFNGLBUFFERDATAPROC)glfwGetProcAddress("glBufferData");

    //Vertexes
    glEnableVertexAttribArray = (PFNGLENABLEVERTEXATTRIBARRAYPROC)glfwGetProcAddress("glEnableVertexAttribArray");
    glVertexAttribPointer = (PFNGLVERTEXATTRIBPOINTERPROC)glfwGetProcAddress("glVertexAttribPointer");

    // check if the graphics driver successfully returned the pointers
    if (!glCreateProgram || !glLinkProgram || !glValidateProgram || !glUseProgram ||!glDeleteProgram) {
        std::cerr << "Error: Failed to load modern OpenGL functions! (Program)" << std::endl;
        return false;
    }
    else if (!glCreateShader || !glShaderSource || !glCompileShader || !glAttachShader || !glDeleteShader || !glGetShaderiv || !glGetShaderInfoLog) {
        std::cerr << "Error: Failed to load modern OpenGL functions! (Shaders)" << std::endl;
        return false;
    }
    else if (!glGenBuffers || !glBindBuffer || !glBufferData) {
        std::cerr << "Error: Failed to load modern OpenGL functions! (Buffers)" << std::endl;
        return false;
    }
    else if (!glBufferData) {
        std::cerr << "Error: Failed to load modern OpenGL functions! (Vertexes)" << std::endl;
        return false;
    }
    //in theory we done need the error messages as we are the true false values of all and then in the main check for it
    return glCreateProgram  && glLinkProgram && glValidateProgram && glUseProgram && glDeleteProgram
        && glCreateShader && glShaderSource && glCompileShader && glAttachShader && glDeleteShader && glGetShaderiv && glGetShaderInfoLog
        && glGenBuffers && glBindBuffer && glBufferData && glGenBuffers&& glBufferData;
}
