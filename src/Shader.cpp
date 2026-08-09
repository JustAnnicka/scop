#include "Shader.hpp"
#include "utils.hpp"
//we are giving OpenGL a string of our shaders source code (they can be read in from a file and be different formats ie binary)
unsigned int CompileShader(unsigned int type, const std::string& source){
        GLCall(unsigned int id = glCreateShader(type));
        //need a checker for if source actually exists.
        const char* src = source.c_str();
        GLCall(glShaderSource(id,1, &src, nullptr));
        GLCall(glCompileShader(id));
        //Add error handling (for syntax, etc)
        int result;
        GLCall(glGetShaderiv(id, GL_COMPILE_STATUS, &result));
        if (result == GL_FALSE){
            int length;
            GLCall(glGetShaderiv(id, GL_INFO_LOG_LENGTH, &length));
            char *message = (char*)alloca(length * sizeof(char)); //alloca = allocate memory that is automatically freed
            GLCall(glGetShaderInfoLog(id, length, &length, message));
            std::cerr << "Error: Failed to compile  " <<(type == GL_VERTEX_SHADER ? "vertex" : "fragment") << "shader!" << std::endl;
            std::cerr << message << std::endl;
            GLCall(glDeleteShader(id));
            return(0);
        }

        return (id);
}
// we this function to give us a unique id for the created shader
unsigned int createShader(const std::string& vertexShader, const std::string& fragmentShader){

    std::string vertexCode;
    std::string fragmentCode;
    std::ifstream vShaderFile;
    std::ifstream fShaderFile;
    
    vShaderFile.exceptions(std::ifstream::failbit | std::ifstream::badbit);
    fShaderFile.exceptions(std::ifstream::failbit | std::ifstream::badbit);
    char* cwd = getcwd(nullptr, 0); // Allocates memory automatically
    if (cwd) {
        std::cerr << cwd << std::endl;
        free(cwd); // Must free manually
    }
    try{
        vShaderFile.open(vertexShader);
        fShaderFile.open(fragmentShader);

        std::stringstream vShaderStream, fShaderStream;
        // read file's buffer contents into streams
        vShaderStream << vShaderFile.rdbuf();
        fShaderStream << fShaderFile.rdbuf();	
        // close file handlers
        vShaderFile.close();
        fShaderFile.close();
        // convert stream into string
        vertexCode   = vShaderStream.str();
        fragmentCode = fShaderStream.str();		
    }
    catch (const std::ios_base::failure& e) {
        std::cerr << "ERROR::SHADER::FILE_NOT_SUCCESSFULLY_READ" << std::endl;
        std::cerr << "System Error Code: " << errno << std::endl;
        std::cerr << "System Error Message: " << std::strerror(errno) << std::endl;
    
    }
    catch (const std::exception& e) {
        // Fallback for other standard exceptions
        std::cerr << "General Error: " << e.what() << std::endl;
    }
    catch(std::ifstream::failure& e){
        std::cout << "ERROR::SHADER::FILE_NOT_SUCCESFULLY_READ" << e.what() << std::endl;
    }
    
    GLCall(unsigned int program = glCreateProgram());
    unsigned int vs = CompileShader(GL_VERTEX_SHADER, vertexCode);
    unsigned int fs = CompileShader(GL_FRAGMENT_SHADER, fragmentCode);

    GLCall(glAttachShader(program, vs));
    GLCall(glAttachShader(program, fs));
    GLCall(glLinkProgram(program));
    GLCall(glValidateProgram(program));

    //Delete shaders(intermediate) as they are now stored in the program
    // -> The shaders are cued for deletion if they are linked to a program that is running (ie. you need to detach shader for actual removal here)
    GLCall(glDeleteShader(vs)); 
    GLCall(glDeleteShader(fs)); 

    return (program);
}