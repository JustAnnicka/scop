//----------- ERROR HANDLING ----------------
//glGetError() is the oldschool way of getting errors (backwards compatiple)
//glDebugMessageCallback() is 4.3 version for errors, gives clearer messages but not backwards compatible
#include "utils.hpp"



void GLClearError(){
    while (glGetError() != GL_NO_ERROR); //this clears all errors

}

/* void GLCheckError(){
    while(GLenum error = glGetError()){
        std::cerr << "[OpenGL Error] (" << error << ")" << std::endl;
    }
} */
bool GLLogCall(const char *function, const char* file, int line){
    if(GLenum error = glGetError()){
        std::cerr << "[OpenGL Error] (" << error << ")" 
        << function << " " << line << std::endl;
        return (false);
    }
    return (true);
}

//write a function that writes the actual name of the error code
