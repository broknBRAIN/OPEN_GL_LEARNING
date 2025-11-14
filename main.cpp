#include "glad/glad.h"      //glad before glfw to load the function's address before hand
#include <GLFW/glfw3.h>
#include <iostream>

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

    //render loop
    while(!glfwWindowShouldClose(window))
    {
        processInput(window);

        //rendering
        glClearColor(0.2f, 0.3f, 0.3f, 1.0f);   //state setting
        glClear(GL_COLOR_BUFFER_BIT);           //state using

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

    glfwTerminate();
    return 0;
}
