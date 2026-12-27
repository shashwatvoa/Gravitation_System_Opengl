#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>

#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include "Gravity.h"
#include "Shader.h"
#include "Camera.h"
#include "Sphere.h"

#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"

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
const int MAX_TRAIL_POINTS = 1000;

bool firstMouse = true;

std::vector<float> sphereVertices;
std::vector<unsigned int> sphereIndices;
std::vector<SphereState> spheres;
std::vector<std::vector<glm::vec3>> sphereTrails;

unsigned int sphereVAO = 0;
unsigned int sphereVBO = 0;
unsigned int sphereEBO = 0;
unsigned int trailVAO = 0;
unsigned int trailVBO = 0;

void renderTrails(Shader& trailShader, const glm::mat4& view, const glm::mat4& projection);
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

    GLFWwindow* window = glfwCreateWindow(
        SCR_WIDTH, SCR_HEIGHT, "Gravitation_System_OpenGL", nullptr, nullptr);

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

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    ImGui::StyleColorsDark();
    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init("#version 330");

    glEnable(GL_DEPTH_TEST);

    Shader shaderProgram("default.vert", "default.frag");
    Shader trailShader("trail.vert", "trail.frag");

    createSphere(sphereVertices, sphereIndices, 0.5f, 36, 18, sphereVAO, sphereVBO, sphereEBO);

    glGenVertexArrays(1, &trailVAO);
    glGenBuffers(1, &trailVBO);

    glBindVertexArray(trailVAO);
    glBindBuffer(GL_ARRAY_BUFFER, trailVBO);

    glBufferData(GL_ARRAY_BUFFER, MAX_TRAIL_POINTS * sizeof(glm::vec3), nullptr, GL_DYNAMIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(glm::vec3), (void*)0);
    glEnableVertexAttribArray(0);

    glBindVertexArray(0);

    // Two-body orbit setup. The positions and velocities are relative
    // to the centre of mass, which remains at the origin.
    const float mass1 = 1.0f;
    const float mass2 = 5.0f;
    const float separation = 4.0f;
    const float orbitFactor = 0.8f;

    const float totalMass = mass1 + mass2;

    float relativeOrbitSpeed = std::sqrt(GRAVITATIONAL_CONSTANT * totalMass / separation);
    relativeOrbitSpeed *= orbitFactor;

    SphereState body1;
    body1.mass = mass1;
    body1.radius = 0.35f;
    body1.renderRadius = body1.radius;
    body1.position = glm::vec3(-mass2 / totalMass * separation, 0.0f, 0.0f);
    body1.velocity = glm::vec3(0.0f, 0.0f, -mass2 / totalMass * relativeOrbitSpeed);

    SphereState body2;
    body2.mass = mass2;
    body2.radius = 0.65f;
    body2.renderRadius = body2.radius;
    body2.position = glm::vec3(mass1 / totalMass * separation, 0.0f, 0.0f);
    body2.velocity = glm::vec3(0.0f, 0.0f, mass1 / totalMass * relativeOrbitSpeed);

    spheres.push_back(body1);
    spheres.push_back(body2);

    for (const auto& sphere : spheres)
    {
        sphereTrails.push_back({ sphere.position });
    }

    while (!glfwWindowShouldClose(window))
    {
        const float currentFrame = static_cast<float>(glfwGetTime());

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

        const glm::mat4 view = camera.GetViewMatrix();
        const glm::mat4 projection = glm::perspective(
            glm::radians(camera.Zoom),
            static_cast<float>(displayWidth) / static_cast<float>(displayHeight),
            0.1f,
            100.0f
        );

        shaderProgram.setMat4("view", view);
        shaderProgram.setMat4("projection", projection);

        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        ImGui::Begin("Gravitational Simulation");

        ImGui::Text("Welcome to Gravity Simulation!");
        ImGui::Text("ImGui is working!");

        ImGui::End();

        ImGui::Render();
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

        simulationAccumulator += deltaTime * SIMULATION_SPEED;

        while (simulationAccumulator >= FIXED_TIMESTEP)
        {
            updateGravitationalPhysics(spheres, FIXED_TIMESTEP);

            for (size_t i = 0; i < spheres.size(); i++)
            {
                sphereTrails[i].push_back(spheres[i].position);

                if (sphereTrails[i].size() > MAX_TRAIL_POINTS)
                    sphereTrails[i].erase(sphereTrails[i].begin());
            }

            simulationAccumulator -= FIXED_TIMESTEP;
        }

        renderTrails(trailShader, view, projection);

        shaderProgram.use();

        for (const auto& sphere : spheres)
        {
            renderSphere(shaderProgram, sphereVAO, sphereIndices, sphere);
        }

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glDeleteVertexArrays(1, &sphereVAO);
    glDeleteBuffers(1, &sphereVBO);
    glDeleteBuffers(1, &sphereEBO);
    glDeleteVertexArrays(1, &trailVAO);
    glDeleteBuffers(1, &trailVBO);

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
    const float xpos = static_cast<float>(xposIn);
    const float ypos = static_cast<float>(yposIn);

    if (firstMouse)
    {
        lastX = xpos;
        lastY = ypos;
        firstMouse = false;
    }

    const float xoffset = xpos - lastX;
    const float yoffset = lastY - ypos;

    lastX = xpos;
    lastY = ypos;

    camera.ProcessMouseMovement(xoffset, yoffset);
}

void scroll_callback(GLFWwindow* window, double xoffset, double yoffset)
{
    camera.ProcessMouseScroll(static_cast<float>(yoffset));
}

void renderTrails(Shader& trailShader, const glm::mat4& view, const glm::mat4& projection)
{
    trailShader.use();

    trailShader.setMat4("view", view);
    trailShader.setMat4("projection", projection);

    glBindVertexArray(trailVAO);
    glBindBuffer(GL_ARRAY_BUFFER, trailVBO);

    glLineWidth(2.0f);

    for (size_t i = 0; i < sphereTrails.size(); i++)
    {
        if (sphereTrails[i].size() < 2) continue;

        glBufferSubData(GL_ARRAY_BUFFER, 0,
            sphereTrails[i].size() * sizeof(glm::vec3),
            sphereTrails[i].data());

        glDrawArrays(GL_LINE_STRIP, 0, (GLsizei)sphereTrails[i].size());
    }

    glBindVertexArray(0);
}