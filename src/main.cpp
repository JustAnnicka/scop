#include "vertexShader.hpp"

int main(void)
{
    GLFWwindow* window;

    /* Initialize the library */
    if (!glfwInit())
        return -1; //can error handle here (print error msg)

    std::cout << glGetString(GL_VERSION) << std::endl;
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
    glClearColor(0.25f, 0.5f, 0.75f, 1.0f);

    float positions[6] = {
        -0.5f, -0.5f, 
         0.0f,  0.5f,
         0.5f, -0.5f
    };

    unsigned int buffer;

    //create a buffer (gets bound to the variable kinda acts as an id for the buffer when it is needed)
    glGenBuffers(1, &buffer);
    glBindBuffer(GL_ARRAY_BUFFER, buffer); //bind the buffer to a type (this is how we select what should be drawn in the window)
    glBufferData(GL_ARRAY_BUFFER, 6 * sizeof(float), positions, GL_STATIC_DRAW);//specify the data (no need to load data into it, but rather give it a size)
    // rather than doing manual number we can do sizeof(positions). Though later I guess we want this to be equal to the different object sizes
    // the size in the BufferData is in bytes
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(float) * 2, (const void*)0); // if we have more attributes ie faces we need to call this again with those dedicated


    //Write actual shader (these will be moved to actuals files)
    std::string vertexShader = 
    "#version 330 core\n"
    "\n"
    "layout(location = 0) in vec4 position;"
    "\n"
    "void main(){\n"
    "gl_Position = position;\n"
    "}\n";

    std::string fragmentShader = 
    "#version 330 core\n"
    "\n"
    "layout(location = 0) out vec4 color;"
    "\n"
    "void main(){\n"
    "color = vec4(1.0, 0.0, 0.0, 1.0);\n"
    "}\n";


    unsigned int shader = createShader(vertexShader, fragmentShader);
    glUseProgram(shader);

    /* Loop until the user closes the window */
    while (!glfwWindowShouldClose(window)){
        /* Render here */

        //Calling the vertex buffer here for when we want to update the image in realtime
        glClear(GL_COLOR_BUFFER_BIT);
        glDrawArrays(GL_TRIANGLES, 0, 3);//we use this if we dont have an index buffer
        //glDrawElements(GL_TRIANGLES, 3, float, NULL);//we use this with an index buffer

        /* Swap front and back buffers */
        glfwSwapBuffers(window);

        /* Poll for and process events */
        glfwPollEvents();
    }

    glfwTerminate();
    return 0;
}