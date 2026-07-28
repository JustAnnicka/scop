#include "functionPointerOpenGL.hpp"

//Actually store te variables
PFNGLCREATESHADERPROC glCreateShader = nullptr;
PFNGLSHADERSOURCEPROC glShaderSource = nullptr;
PFNGLCOMPILESHADERPROC glCompileShader = nullptr;
//helper function to manually fetch the memory addresses
bool loadOpenGLFunctions() {
    glCreateShader  = (PFNGLCREATESHADERPROC)glfwGetProcAddress("glCreateShader");
    glShaderSource  = (PFNGLSHADERSOURCEPROC)glfwGetProcAddress("glShaderSource");
    glCompileShader = (PFNGLCOMPILESHADERPROC)glfwGetProcAddress("glCompileShader");

    // Always check if the graphics driver successfully returned the pointers
    if (!glCreateShader || !glShaderSource || !glCompileShader) {
        std::cerr << "Error: Failed to load modern OpenGL functions!" << std::endl;
        return false;
    }
    return true;
}
