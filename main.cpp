#include "glad/glad.h"      //glad before glfw to load the function's address before hand
#include <GLFW/glfw3.h>
#include <iostream>
#include <math.h>

//vertex shader
const char *vertexShaderSource = "#version 330 core\n"
    "layout (location = 0) in vec3 aPos;\n"
    "void main()\n"
    "{\n"
    "   gl_Position = vec4(aPos.x, aPos.y, aPos.z, 1.0);\n"
    "}\0";

const char *fragmentShaderSource = "#version 330 core\n"
    "out vec4 FragColor;\n"
    "uniform vec4 outColor;\n"
    "void main()\n"
    "{\n"
    "   FragColor = outColor;\n"
    "}\n\0";

void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
    // Callback function to update the viewport of opengl 
    // if the use resizes the glfw window 
    std::cout<<width<<" "<<height<<"\n";
    glViewport(0, 0, width, height);
}  

void processInput(GLFWwindow* window)
{
    if(glfwGetKey(window, GLFW_KEY_ESCAPE) == true)
        glfwSetWindowShouldClose(window, true);
}



int main()
{
    //making the glfw window
    glfwInit();
    //config the window with the windowhint
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    //make the window object
    GLFWwindow* window = glfwCreateWindow(800, 600, "window", 0, 0);
    if(!window)
    {
        std::cout<<"Error creating glfw window";
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);

    //initialise glad before using opengl functions
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        std::cout << "Failed to initialize GLAD" << std::endl;
        return -1;
    } 

    //since the window is handled by glfw
    //open also needs to know the size of the window
    glViewport(0, 0, 800, 600);
    //glfw callback function on window resize
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback); 

    //vertex shader
    unsigned int vertexShader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertexShader, 1, &vertexShaderSource, NULL);
    glCompileShader(vertexShader);
    // check for shader compile errors
    int success;
    char infoLog[512];
    glGetShaderiv(vertexShader, GL_COMPILE_STATUS, &success);
    if (!success)
    {
        glGetShaderInfoLog(vertexShader, 512, NULL, infoLog);
        std::cout << "ERROR::SHADER::VERTEX::COMPILATION_FAILED\n" << infoLog << std::endl;
    }
    // fragment shader
    unsigned int fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragmentShader, 1, &fragmentShaderSource, NULL);
    glCompileShader(fragmentShader);
    // check for shader compile errors
    glGetShaderiv(fragmentShader, GL_COMPILE_STATUS, &success);
    if (!success)
    {
        glGetShaderInfoLog(fragmentShader, 512, NULL, infoLog);
        std::cout << "ERROR::SHADER::FRAGMENT::COMPILATION_FAILED\n" << infoLog << std::endl;
    }
    // link shaders
    unsigned int shaderProgram = glCreateProgram();
    glAttachShader(shaderProgram, vertexShader);
    glAttachShader(shaderProgram, fragmentShader);
    glLinkProgram(shaderProgram);
    // check for linking errors
    glGetProgramiv(shaderProgram, GL_LINK_STATUS, &success);
    if (!success) {
        glGetProgramInfoLog(shaderProgram, 512, NULL, infoLog);
        std::cout << "ERROR::SHADER::PROGRAM::LINKING_FAILED\n" << infoLog << std::endl;
    }
    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);

    float vertices[] = {
     0.5f,  0.5f, 0.0f,  // top right
     0.5f, -0.5f, 0.0f,  // bottom right
    -0.5f, -0.5f, 0.0f,  // bottom left
    -0.5f,  0.5f, 0.0f   // top left 
    };
    unsigned int indices[] = {  // note that we start from 0!
        0, 1, 3,   // first triangle
        1, 2, 3    // second triangle
    };  

    unsigned int VBO, VAO, EBO;
    //create all the buffers
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &EBO);
    //binds current vao
    //all vertex attribute calls below will now link to this vao
    glBindVertexArray(VAO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3*sizeof(GL_FLOAT), (void*)0);
    glEnableVertexAttribArray(0);   //enables the attribute

    glBindBuffer(GL_ARRAY_BUFFER, 0);   //we can unbind vbo, as vao is linked with data by the attribute so don't need vbo
    //but don't unbind the ebo, as that is tracked thoughout
    // unbind the VAO
    // so later attribute calls dont affect this vao
    glBindVertexArray(0);

    //render loop
    while(!glfwWindowShouldClose(window))
    {
        processInput(window);

        //rendering
        glClearColor(0.2f, 0.3f, 0.3f, 1.0f);   //state setting
        glClear(GL_COLOR_BUFFER_BIT);           //state using

        //getting the location of the uniform
        int vertexColorLocation = glGetUniformLocation(shaderProgram, "outColor");

        glUseProgram(shaderProgram);
        //update the uniform, only done after the shader is in use
        //as only that value is update which shader is in use
        float timeValue = glfwGetTime();
        float greenValue = sin(timeValue) / 2.0f + 0.5f; //change the range of sin to 0 - 1
        glUniform4f(vertexColorLocation, 0, greenValue, 0, 1);

        glBindVertexArray(VAO);
        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);

        //swap color buffers on each frame
        //double buffer
        //front buffer - on screen shows image
        //back buffer - frame is being constructed
        //then they are switched
        glfwSwapBuffers(window);
        //poll events check for events(like keypress, mouse movement, etc)
        //calls appropriate callback accordingly
        glfwPollEvents();
    }
    //unbound every thing, deallocate the resources
    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
    glDeleteBuffers(1, &EBO);
    glDeleteProgram(shaderProgram);

    glfwTerminate();
    return 0;
}
