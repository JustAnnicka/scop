#include "vertexShader.hpp"

//we are giving OpenGL a string of our shaders source code (they can be read in from a file and be different formats ie binary)
unsigned int CompileShader(unsigned int type, const std::string& source){
        unsigned int id = glCreateShader(type);
        //need a checker for if source actually exists.
        const char* src = source.c_str();
        glShaderSource(id,1, &src, nullptr);
        glCompileShader(id);
        //Add error handling (for syntax, etc)
        int result;
        glGetShaderiv(id, GL_COMPILE_STATUS, &result);
        if (result == GL_FALSE){
            int length;
            glGetShaderiv(id, GL_INFO_LOG_LENGTH, &length);
            char *message = (char*)alloca(length * sizeof(char)); //alloca = allocate memory that is automatically freed
            glGetShaderInfoLog(id, length, &length, message);
            std::cerr << "Error: Failed to compile  " <<(type == GL_VERTEX_SHADER ? "vertex" : "fragment") << "shader!" << std::endl;
            std::cerr << message << std::endl;
            glDeleteShader(id);
            return(0);
        }

        return (id);
}
// we this function to give us a unique id for the created shader
unsigned int createShader(const std::string& vertexShader, const std::string& fragmentShader){
    unsigned int program = glCreateProgram();
    unsigned int vs = CompileShader(GL_VERTEX_SHADER, vertexShader);
    unsigned int fs = CompileShader(GL_FRAGMENT_SHADER, fragmentShader);

    glAttachShader(program, vs);
    glAttachShader(program, fs);
    glLinkProgram(program);
    glValidateProgram(program);

    //Delete shaders(intermediate) as they are now stored in the program
    // -> The shaders are cued for deletion if they are linked to a program that is running (ie. you need to detach shader for actual removal here)
    glDeleteShader(vs); 
    glDeleteShader(fs); 

    return (program);
}