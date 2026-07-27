//#include <GLFW/glfw3.h>
#define GLFW_INCLUDE_NONE // Prevents GLFW from automatically loading system gl.h
// above addition is due being forced to manually handle the OpenGL pointers for functions
#include <iostream>
#include <GLFW/glfw3.h>
#include <GL/gl.h>
// test main

// 1. Define the official Khronos OpenGL data types and function pointer signatures
typedef unsigned int GLuint;
typedef unsigned int GLenum;
typedef int GLint;
typedef char GLchar;
typedef int GLsizei;

typedef GLuint (APIENTRY * PFNGLCREATESHADERPROC) (GLenum type);
typedef void (APIENTRY * PFNGLSHADERSOURCEPROC) (GLuint shader, GLsizei count, const GLchar* const* string, const GLint* length);
typedef void (APIENTRY * PFNGLCOMPILESHADERPROC) (GLuint shader);

// 2. Declare global variables to hold the function pointers
PFNGLCREATESHADERPROC glCreateShader = nullptr;
PFNGLSHADERSOURCEPROC glShaderSource = nullptr;
PFNGLCOMPILESHADERPROC glCompileShader = nullptr;

// 3. Create a helper function to manually fetch the memory addresses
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

/* int main(){
    
    GLFWwindow* window;

    if(!glfwInit()){
        return (-1);
    }

    window = glfwCreateWindow(640, 480, "Window", NULL, NULL);
    glfwMakeContextCurrent(window);


    while(!glfwWindowShouldClose(window)){
        glfwPollEvents();

        //glClear(GL_COLOR_BUFFER_BIT);

        glfwSwapBuffers(window);
    }

    glfwTerminate();
    return (0);
}
 */


int main(void)
{
    GLFWwindow* window;

    /* Initialize the library */
    if (!glfwInit())
        return -1;

    /* Create a windowed mode window and its OpenGL context */
    window = glfwCreateWindow(640, 480, "OpenGL", NULL, NULL);
    if (!window)
    {
        glfwTerminate();
        return -1;
    }

    /* Make the window's context current */
    glfwMakeContextCurrent(window);

    //Setting color or window
    glClearColor(0.25f, 0.5f, 0.75f, 1.0f);
    /* Loop until the user closes the window */
    while (!glfwWindowShouldClose(window))
    {
        /* Render here */
     
        glClear(GL_COLOR_BUFFER_BIT);

        /* Swap front and back buffers */
        glfwSwapBuffers(window);

        /* Poll for and process events */
        glfwPollEvents();
    }

    glfwTerminate();
    return 0;
}