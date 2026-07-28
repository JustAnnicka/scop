#include "functionPointerOpenGL.hpp"


PFNGLCREATESHADERPROC glCreateShader = nullptr;
PFNGLSHADERSOURCEPROC glShaderSource = nullptr;
PFNGLCOMPILESHADERPROC glCompileShader = nullptr;

PFNGLCREATEBUFFERSPROC glGenBuffers = nullptr;
PFNGLBINDBUFFERSPROC glBindBuffer = nullptr;
PFNGLBUFFERDATAPROC glBufferData = nullptr;

PFNGLENABLEVERTEXATTRIBARRAYPROC glEnableVertexAttribArray = nullptr;
PFNGLVERTEXATTRIBPOINTERPROC glVertexAttribPointer = nullptr;

//helper function to manually fetch the memory addresses
bool loadOpenGLFunctions() {
    //Shaders
    glCreateShader  = (PFNGLCREATESHADERPROC)glfwGetProcAddress("glCreateShader");
    glShaderSource  = (PFNGLSHADERSOURCEPROC)glfwGetProcAddress("glShaderSource");
    glCompileShader = (PFNGLCOMPILESHADERPROC)glfwGetProcAddress("glCompileShader");

    //Buffers
    glGenBuffers = (PFNGLGENBUFFERSPROC)glfwGetProcAddress("glGenBuffers");
    glBindBuffer = (PFNGLBINDBUFFERPROC)glfwGetProcAddress("glBindBuffer");
    glBufferData = (PFNGLBUFFERDATAPROC)glfwGetProcAddress("glBufferData");

    //Vertexes
    glEnableVertexAttribArray = (PFNGLENABLEVERTEXATTRIBARRAYPROC)glfwGetProcAddress("glEnableVertexAttribArray");
    glVertexAttribPointer = (PFNGLVERTEXATTRIBPOINTERPROC)glfwGetProcAddress("glVertexAttribPointer");

    // Always check if the graphics driver successfully returned the pointers
    if (!glCreateShader || !glShaderSource || !glCompileShader) {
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
    //in theory we done need the error messages as we are sending the pointer and then in the main check for null
    return glCreateShader && glShaderSource && glCompileShader
        && glGenBuffers && glBindBuffer && glBufferData && glGenBuffers&& glBufferData;
}
