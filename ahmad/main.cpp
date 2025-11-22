#include "glad/glad.h"
#include "GLFW/glfw3.h"

#include <iostream>
#include <vector>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "shader.h"
#include "mesh.h"

// RapidJSON مأخود من موقع
#include "scene_loader.h"

 glm::vec3 cameraPos = glm::vec3(0.0f, 3.0f, 10.0f);
glm::vec3 cameraFront = glm::vec3(0.0f, 0.0f, -1.0f);
glm::vec3 cameraUp = glm::vec3(0.0f, 1.0f, 0.0f);
float yaw = -90.0f, pitch = 0.0f;
float lastX = 400, lastY = 300;
bool firstMouse = true;
float fov = 45.0f;
float deltaTime = 0.0f, lastFrame = 0.0f;




void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{

    glViewport(0, 0, width, height);
}

void mouse_callback(GLFWwindow* window, double xpos, double ypos) 
{

    if (firstMouse) { lastX = (float)xpos; lastY = (float)ypos; firstMouse = false; }
    float xoffset = (float)xpos - lastX;
    float yoffset = lastY - (float)ypos;
    lastX = (float)xpos; lastY = (float)ypos;


    float sensitivity = 0.1f;
    xoffset *= sensitivity; yoffset *= sensitivity;
    yaw += xoffset; pitch += yoffset;
    
    
    if (pitch > 89.0f) pitch = 89.0f;
    if (pitch < -89.0f) pitch = -89.0f;

    glm::vec3 front;
  
    front.x = cos(glm::radians(yaw)) * cos(glm::radians(pitch));
    front.y = sin(glm::radians(pitch));
    front.z = sin(glm::radians(yaw)) * cos(glm::radians(pitch));
 
    cameraFront = glm::normalize(front);


}

void scroll_callback(GLFWwindow* window, double, double yoffset) 
{

    fov -= (float)yoffset;

    if (fov < 1.0f) 
        fov = 1.0f;
    if (fov > 90.0f)
        fov = 90.0f;

}

void processInput(GLFWwindow* window)
{


    float currentFrame = (float)glfwGetTime();
    deltaTime = currentFrame - lastFrame;
    lastFrame = currentFrame;
    float speed = 5.0f * deltaTime;
    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) cameraPos += speed * cameraFront;
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) cameraPos -= speed * cameraFront;
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) cameraPos -= glm::normalize(glm::cross(cameraFront, cameraUp)) * speed;
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) cameraPos += glm::normalize(glm::cross(cameraFront, cameraUp)) * speed;
}

int main() 
{


    if (!glfwInit())
    {
        std::cerr << "Failed to init GLFW\n"; 
        
        return -1;
    }
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(1280, 720, "ModernOpenGLScene", NULL, NULL);
    if (!window) 
    {
        std::cerr << "Failed to create window\n"; glfwTerminate(); 
    return -1; 
    }

    glfwMakeContextCurrent(window);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cerr << "Failed to init GLAD\n"; 
        
        return -1;
    }

    glEnable(GL_DEPTH_TEST);

    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
    glfwSetCursorPosCallback(window, mouse_callback);
    glfwSetScrollCallback(window, scroll_callback);
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

     Mesh cubeMesh = CreateCubeMesh();
    Mesh pyramidMesh = CreatePyramidMesh();
    Mesh sphereMesh = CreateSphereMesh(20, 20);  

     std::vector<SceneInstance> instances;
    bool ok = LoadSceneFromJSON("scene.json", instances, cubeMesh, pyramidMesh, sphereMesh);
    if (!ok) 
    {
        std::cerr << "failed to load scene.json\n";
     }

     Shader shader;
    if (!shader.LoadFromFiles("shaders/phong.vert", "shaders/phong.frag")) 
    {
        std::cerr << "Failed to load shaders\n";
        
        return -1;
    }

    glm::vec3 lightPos(10.0f, 10.0f, 10.0f);

    while (!glfwWindowShouldClose(window)) 
    
    {
        processInput(window);
    
        glClearColor(0.1f, 0.12f, 0.15f, 1.0f);
        
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        shader.Use();
        
        glm::mat4 view = glm::lookAt(cameraPos, cameraPos + cameraFront, cameraUp);
        glm::mat4 projection = glm::perspective(glm::radians(fov), 1280.0f / 720.0f, 0.1f, 1000.0f);

        shader.SetMat4("view", glm::value_ptr(view));
        shader.SetMat4("projection", glm::value_ptr(projection));
        shader.SetVec3("lightPos", lightPos.x, lightPos.y, lightPos.z);
        shader.SetVec3("viewPos", cameraPos.x, cameraPos.y, cameraPos.z);

         for (const auto& inst : instances) 
         {
 
             glm::mat4 model = glm::mat4(1.0f);
            model = glm::translate(model, inst.position);
            model = glm::rotate(model, glm::radians(inst.rotation.x), glm::vec3(1, 0, 0));
            model = glm::rotate(model, glm::radians(inst.rotation.y), glm::vec3(0, 1, 0));
            model = glm::rotate(model, glm::radians(inst.rotation.z), glm::vec3(0, 0, 1));
            model = glm::scale(model, inst.scale);

            shader.SetMat4("model", glm::value_ptr(model));
            shader.SetVec3("objectColor", inst.color.x, inst.color.y, inst.color.z);

             if (inst.mesh) inst.mesh->Draw();
        }

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwDestroyWindow(window);

    glfwTerminate();
    return 0;
}
