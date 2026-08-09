#include "Shader.hpp"
#include "utils.hpp"

int main(void)
{
    GLFWwindow* window;

    /* Initialize the library */
    if (!glfwInit())
        return -1; //can error handle here (print error msg)

    std::cerr << glGetString(GL_VERSION) << std::endl; //dunno why my cout does not work correctly
    /* Create a windowed mode window and its OpenGL context */
    window = glfwCreateWindow(640, 480, "OpenGL", NULL, NULL);
    if (!window){
        glfwTerminate();
        return -1;
    }
     /* Make the window's context current */
    glfwMakeContextCurrent(window);

    if (!loadOpenGLFunctions()) {
        std::cerr << "Failed to load OpenGL functions!" << std::endl;
        return -1;                     // don't continue if loading failed
    }

    //Setting color or window
    GLCall(glClearColor(0.25f, 0.5f, 0.75f, 1.0f));

    //Vertex buffer
    float positions[] = {
        -0.5f, -0.5f, // [0] 
         0.5f, -0.5f, // [1]
         0.5f,  0.5f, // [2]
        -0.5f,  0.5f  // [3]
    };

    //IndexBuffer - always need to be unsigned ints (to be a valid reference to an index)
    unsigned int indicies[] = {
        0, 1, 2, //these reference the index of the needed point in position
        2, 3, 0
    };

    unsigned int buffer;

    //create a buffer (gets bound to the variable kinda acts as an id for the buffer when it is needed)
    GLCall(glGenBuffers(1, &buffer));
    GLCall(glBindBuffer(GL_ARRAY_BUFFER, buffer)); //bind the buffer to a type (this is how we select what should be drawn in the window)
    GLCall(glBufferData(GL_ARRAY_BUFFER, sizeof(positions), positions, GL_STATIC_DRAW));//specify the data (no need to load data into it, but rather give it a size)

    unsigned int ibo; //index buffer object

    GLCall(glGenBuffers(1, &ibo));
    GLCall(glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ibo)); //bind the buffer to a type (this is how we select what should be drawn in the window)
    GLCall(glBufferData(GL_ELEMENT_ARRAY_BUFFER, 6 * sizeof(unsigned int), indicies, GL_STATIC_DRAW));//specify the data (no need to load data into it, but rather give it a size)

    GLCall(glEnableVertexAttribArray(0));
    GLCall(glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(float) * 2, (const void*)0)); // if we have more attributes ie faces we need to call this again with those dedicated

    //Encountering weird problem where at times the cwd is the root and other times the build directory. Causing errors with opening the files [this is due to  VScode run button excecuting the program from cwd of terminal]
    std::string vertexShader = "res/shaders/vertexShader.vs";
    std::string fragmentShader = "res/shaders/normalShader.fs";

    unsigned int shader = createShader(vertexShader, fragmentShader);
    GLCall(glUseProgram(shader));

    /* Loop until the user closes the window */
    while (!glfwWindowShouldClose(window)){
        /* Render here */

        //Calling the vertex buffer here for when we want to update the image in realtime
        GLCall(glClear(GL_COLOR_BUFFER_BIT));
      //glDrawArrays(GL_TRIANGLES, 0, 3);//we use this if we dont have an index buffer
        
        GLCall(glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, nullptr)); //we use this with an index buffer
        //ASSERT(GLLogCall());

        /* Swap front and back buffers */
        GLCall(glfwSwapBuffers(window);)

        /* Poll for and process events */
        glfwPollEvents();
    }

    GLCall(glDeleteProgram(shader));
    glfwTerminate();
    return 0;
}