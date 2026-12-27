#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>

#include <glad/glad.h>
#include <GLFW/glfw3.h>

#define GLM_ENABLE_EXPERIMENTAL
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <glm/gtx/quaternion.hpp>

#include "Gravity.h"
#include "Shader.h"
#include "Camera.h"
#include "Sphere.h"

const unsigned int SCR_WIDTH = 1600;
const unsigned int SCR_HEIGHT = 800;

Camera camera(glm::vec3(0.0f, 3.0f, 12.0f));

float deltaTime = 0.0f;
float lastFrame = 0.0f;

float lastX = SCR_WIDTH / 2.0f;
float lastY = SCR_HEIGHT / 2.0f;

double simulationAccumulator = 0.0;

constexpr float SIMULATION_SPEED = 1.0f;
constexpr float FIXED_TIMESTEP = 1.0f / 120.0f;

bool firstMouse = true;

std::vector<float> sphereVertices;
std::vector<unsigned int> sphereIndices;
std::vector<SphereState> spheres;

unsigned int sphereVAO = 0;
unsigned int sphereVBO = 0;
unsigned int sphereEBO = 0;

void processInput(GLFWwindow* window);
void framebuffer_size_callback(GLFWwindow* window, int width, int height);
void mouse_callback(GLFWwindow* window, double xposIn, double yposIn);
void scroll_callback(GLFWwindow* window, double xoffset, double yoffset);

int main()
{
    if (!glfwInit())
    {
        std::cout << "Failed to initialize GLFW\n";
        return -1;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "Gravitation_System_OpenGL", nullptr, nullptr);

    if (!window)
    {
        std::cout << "Failed to create GLFW window\n";
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);

    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
    glfwSetCursorPosCallback(window, mouse_callback);
    glfwSetScrollCallback(window, scroll_callback);

    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        std::cout << "Failed to initialize GLAD\n";
        glfwTerminate();
        return -1;
    }

    glEnable(GL_DEPTH_TEST);

    Shader shaderProgram("default.vert", "default.frag");

    createSphere(sphereVertices, sphereIndices, 0.5f, 36, 18, sphereVAO, sphereVBO, sphereEBO);

    const float mass1 = 1.0f;
    const float mass2 = 5.0f;

    const float separation = 4.0f;
    const float orbitFactor = 0.8f;

    float totalMass = mass1 + mass2;

    float relativeOrbitSpeed = std::sqrt(GRAVITATIONAL_CONSTANT * totalMass / separation);

    relativeOrbitSpeed *= orbitFactor;

    for (int i = 0; i < 2; i++)
    {
        SphereState s;

        s.mass = (i == 0) ? mass1 : mass2;

        s.radius = (i == 0) ? 0.35f : 0.65f;
        s.renderRadius = s.radius;

        if (i == 0)
        {
            s.position = glm::vec3(-mass2 / totalMass * separation, 0.0f, 0.0f);
            s.velocity = glm::vec3(0.0f, 0.0f, -mass2 / totalMass * relativeOrbitSpeed);
        }
        else
        {
            s.position = glm::vec3(mass1 / totalMass * separation, 0.0f, 0.0f);
            s.velocity = glm::vec3(0.0f, 0.0f, mass1 / totalMass * relativeOrbitSpeed);
        }

        s.angularVelocity = glm::vec3(1.0f);
        s.orientation = glm::quat(1.0f, 0.0f, 0.0f, 0.0f);

        s.isSleeping = false;
        s.sleepTimer = 0.0f;

        initSphere(s);
        spheres.push_back(s);
    }

    while (!glfwWindowShouldClose(window))
    {
        float currentFrame = static_cast<float>(glfwGetTime());

        deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;

        deltaTime = std::min(deltaTime, 0.016f);

        processInput(window);

        int displayWidth, displayHeight;
        glfwGetFramebufferSize(window, &displayWidth, &displayHeight);

        if (displayHeight == 0 || displayWidth == 0)
        {
            glfwPollEvents();
            continue;
        }

        glClearColor(0.02f, 0.07f, 0.12f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        shaderProgram.use();

        glm::mat4 view = camera.GetViewMatrix();

        glm::mat4 projection = glm::perspective(glm::radians(camera.Zoom), static_cast<float>(displayWidth) / static_cast<float>(displayHeight), 0.1f, 100.0f);

        shaderProgram.setMat4("view", view);
        shaderProgram.setMat4("projection", projection);

        simulationAccumulator += deltaTime * SIMULATION_SPEED;

        while (simulationAccumulator >= FIXED_TIMESTEP)
        {
            // 1. Update gravity and movement
            updateGravitationalPhysics(spheres, FIXED_TIMESTEP);

            // 2. Check collisions between every pair
            for (size_t i = 0; i < spheres.size(); i++)
            {
                for (size_t j = i + 1; j < spheres.size(); j++)
                {
                    handleSphereCollision(spheres[i], spheres[j]);
                }
            }

            simulationAccumulator -= FIXED_TIMESTEP;
        }

        for (const auto& s : spheres)
        {
            renderSphere(shaderProgram, sphereVAO, sphereIndices, s);
        }

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glDeleteVertexArrays(1, &sphereVAO);
    glDeleteBuffers(1, &sphereVBO);
    glDeleteBuffers(1, &sphereEBO);

    glfwTerminate();

    return 0;
}

void processInput(GLFWwindow* window)
{
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);

    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
        camera.ProcessKeyboard(FORWARD, deltaTime);

    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
        camera.ProcessKeyboard(BACKWARD, deltaTime);

    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
        camera.ProcessKeyboard(LEFT, deltaTime);

    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
        camera.ProcessKeyboard(RIGHT, deltaTime);
}

void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
    glViewport(0, 0, width, height);
}

void mouse_callback(GLFWwindow* window, double xposIn, double yposIn)
{
    float xpos = static_cast<float>(xposIn);
    float ypos = static_cast<float>(yposIn);

    if (firstMouse)
    {
        lastX = xpos;
        lastY = ypos;
        firstMouse = false;
    }

    float xoffset = xpos - lastX;
    float yoffset = lastY - ypos;

    lastX = xpos;
    lastY = ypos;

    camera.ProcessMouseMovement(xoffset, yoffset);
}

void scroll_callback(GLFWwindow* window, double xoffset, double yoffset)
{
    camera.ProcessMouseScroll(static_cast<float>(yoffset));
}