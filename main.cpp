#include "glad/glad.h"      //glad before glfw to load the function's address before hand
#include <GLFW/glfw3.h>
#include <iostream>
#include <math.h>
#include "include/shader.h"
#include "include/stb_image.h"

//opengl mathematics
#include "include/glm/glm/glm.hpp"
#include "include/glm/glm/gtc/matrix_transform.hpp"
#include "include/glm/glm/gtc/type_ptr.hpp"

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

    Shader shader(
        "include/shaders/vertexShader.vs", 
        "include/shaders/fragShader.fs"
    );

    float vertices[] = {
        // positions          // colors           // texture coords
        0.5f,  0.5f, 0.0f,   1.0f, 0.0f, 0.0f,   1.0f, 1.0f,   // top right
        0.5f, -0.5f, 0.0f,   0.0f, 1.0f, 0.0f,   1.0f, 0.0f,   // bottom right
        -0.5f, -0.5f, 0.0f,   0.0f, 0.0f, 1.0f,   0.0f, 0.0f,   // bottom left
        -0.5f,  0.5f, 0.0f,   1.0f, 1.0f, 0.0f,   0.0f, 1.0f    // top left 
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

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8*sizeof(GL_FLOAT), (void*)0);
    glEnableVertexAttribArray(0);   //enables the attribute

    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8*sizeof(GL_FLOAT), (void*)(3*sizeof(GL_FLOAT)));
    glEnableVertexAttribArray(1);

    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8*sizeof(GL_FLOAT), (void*)(6*sizeof(GL_FLOAT)));
    glEnableVertexAttribArray(2);

    glBindBuffer(GL_ARRAY_BUFFER, 0);   //we can unbind vbo, as vao is linked with data by the attribute so don't need vbo
    //but don't unbind the ebo, as that is tracked thoughout
    // unbind the VAO
    // so later attribute calls dont affect this vao
    glBindVertexArray(0);

    //texture
    unsigned int texture;
    glGenTextures(1, &texture);
    glBindTexture(GL_TEXTURE_2D, texture);
    //all calls will affect the GL_TEXTURE_2D buffer now
    // set the texture wrapping parameters
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);	// set texture wrapping to GL_REPEAT (default wrapping method)
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    // set texture filtering parameters
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    //load the image
    int width, height, nrChannels;
    unsigned char* data = stbi_load(
        "textures/wall.jpg", 
        &width, 
        &height, 
        &nrChannels, 
        0
    );
    if(data)
    {
        //fill the loaded char* image (byte array)
        //to the texture_2d buffer
        glTexImage2D(
            GL_TEXTURE_2D, 
            0,      //mipmap level
            GL_RGB, 
            width, 
            height, 
            0, 
            GL_RGB, 
            GL_UNSIGNED_BYTE, 
            data
        );
        glGenerateMipmap(GL_TEXTURE_2D);
    }
    else
    {
        auto abs = std::filesystem::absolute("texture/wall.jpg");
        std::cout << "Absolute path: " << abs << "\n";
        std::cout<<"Error loading texture\n";
    }
    stbi_image_free(data);

    unsigned int texture1;
    glGenTextures(1, &texture1);
    glBindTexture(GL_TEXTURE_2D, texture1);
    //substiquent calls will affect the texture1
    // set the texture wrapping parameters
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);	// set texture wrapping to GL_REPEAT (default wrapping method)
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    // set texture filtering parameters
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    //load the image
    data = stbi_load(
        "textures/awesomeface.png", 
        &width, 
        &height, 
        &nrChannels, 
        0
    );
    if(data)
    {
        //fill the loaded char* image (byte array)
        //to the texture_2d buffer
        glTexImage2D(
            GL_TEXTURE_2D, 
            0,      //mipmap level
            GL_RGB, 
            width, 
            height, 
            0, 
            GL_RGBA, 
            GL_UNSIGNED_BYTE, 
            data
        );
        glGenerateMipmap(GL_TEXTURE_2D);
    }
    else
    {
        auto abs = std::filesystem::absolute("texture/wall.jpg");
        std::cout << "Absolute path: " << abs << "\n";
        std::cout<<"Error loading texture\n";
    }
    stbi_image_free(data);

    shader.use();
    glUniform1i(glGetUniformLocation(shader.ID, "ourTexture"), 0);
    shader.setInt("ourTexture1", 1);

    //render loop
    while(!glfwWindowShouldClose(window))
    {
        processInput(window);

        //rotating the rectangle
        glm::mat4 trans = glm::mat4(1.0f);
        trans = glm::translate(trans, glm::vec3(0.5f, -0.5f, 0.0f));
        trans = glm::rotate(trans, (float)glfwGetTime(), glm::vec3(0.0f, 0.0f, 1.0f));

        //rendering
        glClearColor(0.2f, 0.3f, 0.3f, 1.0f);   //state setting
        glClear(GL_COLOR_BUFFER_BIT);           //state using

        unsigned int transformLoc = glGetUniformLocation(shader.ID, "transform");

        
        glUniformMatrix4fv(transformLoc, 1, GL_FALSE, glm::value_ptr(trans));
        //shader_id, number of matrics, transform the matrix, matrix_data inside val_ptr as opengl
        //can not handle the gml mat4 directly

        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, texture);
        glActiveTexture(GL_TEXTURE1);
        glBindTexture(GL_TEXTURE_2D, texture1);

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

    glfwTerminate();
    return 0;
}
