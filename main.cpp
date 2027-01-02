#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>
#include <cstring>
#include <cstdio>
#include <string>

#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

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
constexpr int MAX_TRAIL_POINTS = 1000;

bool firstMouse = true;
bool simulationPaused = false;
bool showTrails = true;
bool cameraMouseMode = false;

std::vector<float> sphereVertices;
std::vector<unsigned int> sphereIndices;
std::vector<SphereState> spheres;
std::vector<std::vector<glm::vec3>> sphereTrails;

unsigned int sphereVAO = 0;
unsigned int sphereVBO = 0;
unsigned int sphereEBO = 0;
unsigned int trailVAO = 0;
unsigned int trailVBO = 0;

void renderTrails(Shader& trailShader, const glm::mat4& view, const glm::mat4& projection, const std::vector<SphereState>& bodies);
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

    // Keep the cursor visible so the ImGui controls can be used.
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);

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

    createSphere(
        sphereVertices, sphereIndices, 0.5f, 36, 18,
        sphereVAO, sphereVBO, sphereEBO
    );

    glGenVertexArrays(1, &trailVAO);
    glGenBuffers(1, &trailVBO);

    glBindVertexArray(trailVAO);
    glBindBuffer(GL_ARRAY_BUFFER, trailVBO);
    glBufferData(
        GL_ARRAY_BUFFER,
        MAX_TRAIL_POINTS * sizeof(glm::vec3),
        nullptr,
        GL_DYNAMIC_DRAW
    );

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(glm::vec3), (void*)0);
    glEnableVertexAttribArray(0);
    glBindVertexArray(0);

    // Initial two-body orbit. Additional bodies can be created from ImGui.
    const float mass1 = 1.0f;
    const float mass2 = 5.0f;
    const float separation = 4.0f;
    const float orbitFactor = 0.8f;
    const float totalMass = mass1 + mass2;

    float relativeOrbitSpeed = std::sqrt(
        GRAVITATIONAL_CONSTANT * totalMass / separation
    );
    relativeOrbitSpeed *= orbitFactor;

    SphereState body1;
    body1.mass = mass1;
    body1.radius = 0.35f;
    body1.renderRadius = body1.radius;
    body1.position = glm::vec3(-mass2 / totalMass * separation, 0.0f, 0.0f);
    body1.velocity = glm::vec3(
        0.0f, 0.0f, -mass2 / totalMass * relativeOrbitSpeed
    );

    SphereState body2;
    body2.mass = mass2;
    body2.radius = 0.65f;
    body2.renderRadius = body2.radius;
    body2.position = glm::vec3(mass1 / totalMass * separation, 0.0f, 0.0f);
    body2.velocity = glm::vec3(
        0.0f, 0.0f, mass1 / totalMass * relativeOrbitSpeed
    );

    spheres.push_back(body1);
    spheres.push_back(body2);

    for (const auto& sphere : spheres)
        sphereTrails.push_back({ sphere.position });

    int selectedBody = 0;
    struct SpherePreset
    {
        char label[64] = "Sphere preset";
        float mass = 1.0f;
        float radius = 0.5f;
        glm::vec3 position = glm::vec3(0.0f);
        glm::vec3 velocity = glm::vec3(0.0f);
        glm::vec3 color = glm::vec3(0.2f, 0.55f, 0.95f);
        glm::vec3 trailColor = glm::vec3(0.2f, 0.8f, 1.0f);
    };
    std::vector<SpherePreset> spherePresets;
    char newPresetLabel[64] = "Orbiting body";
    bool showScratchpadWindow = false;
    bool confirmClearScratchpad = false;
    std::vector<glm::vec3> inspectorForces;
    float newBodyMass = 0.5f;
    glm::vec3 newBodyPosition(0.0f, 0.0f, 4.0f);
    glm::vec3 newBodyVelocity(2.0f, 0.0f, 0.0f);
    glm::vec3 newBodyColor(0.2f, 0.55f, 0.95f);
    glm::vec3 newBodyTrailColor(0.2f, 0.8f, 1.0f);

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

        // Start the ImGui frame and expose simulation controls.
        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        ImGui::SetNextWindowSize(ImVec2(430.0f, 760.0f), ImGuiCond_FirstUseEver);
        ImGui::Begin("Gravitational Simulation");
        ImGui::Text("N-body gravitational simulator");
        ImGui::Text("Bodies: %d", static_cast<int>(spheres.size()));
        ImGui::Checkbox("Pause simulation", &simulationPaused);
        ImGui::SameLine();
        ImGui::Checkbox("Show orbital trails", &showTrails);
        if (ImGui::Checkbox("Camera mouse mode (F1 to toggle)", &cameraMouseMode))
        {
            glfwSetInputMode(window, GLFW_CURSOR, cameraMouseMode ? GLFW_CURSOR_DISABLED : GLFW_CURSOR_NORMAL);
            firstMouse = true;
        }
        if (ImGui::Button("Clear all trails"))
        {
            for (size_t i = 0; i < spheres.size(); ++i)
            {
                sphereTrails[i].clear();
                sphereTrails[i].push_back(spheres[i].position);
            }
        }

        ImGui::Separator();
        ImGui::Text("Global physics");
        ImGui::DragFloat("Gravity constant (G)", &GRAVITATIONAL_CONSTANT, 0.1f, 0.01f, 1000.0f, "%.3f");

        // Dynamic inspector: selection is an index into the same value-owned vector used by rendering.
        ImGui::Separator();
        ImGui::Text("Sphere Inspector");
        if (spheres.empty())
        {
            selectedBody = -1;
            ImGui::TextDisabled("No spheres in the simulation.");
        }
        else
        {
            selectedBody = std::max(0, std::min(selectedBody, static_cast<int>(spheres.size()) - 1));
            ImGui::Text("Select a body");
            for (int i = 0; i < static_cast<int>(spheres.size()); ++i)
            {
                ImGui::PushID(i);
                char bodyLabel[48];
                std::snprintf(bodyLabel, sizeof(bodyLabel), "Sphere %d  |  m %.3f", i + 1, spheres[i].mass);
                if (ImGui::Selectable(bodyLabel, selectedBody == i, 0, ImVec2(0.0f, 0.0f)))
                    selectedBody = i;
                ImGui::PopID();
            }

            SphereState& selected = spheres[static_cast<size_t>(selectedBody)];
            calculateGravitationalForce(spheres, inspectorForces);
            const glm::vec3 force = inspectorForces[static_cast<size_t>(selectedBody)];
            const glm::vec3 acceleration = selected.mass > 0.0f ? force / selected.mass : glm::vec3(0.0f);
            const float speed = glm::length(selected.velocity);
            const double kinetic = selected.mass > 0.0f
                ? 0.5 * static_cast<double>(selected.mass) * glm::dot(selected.velocity, selected.velocity) : 0.0;

            ImGui::Separator();
            ImGui::Text("Sphere %d state", selectedBody + 1);
            ImGui::Text("Position:      %.4f, %.4f, %.4f", selected.position.x, selected.position.y, selected.position.z);
            ImGui::Text("Velocity:      %.4f, %.4f, %.4f", selected.velocity.x, selected.velocity.y, selected.velocity.z);
            ImGui::Text("Acceleration:  %.4f, %.4f, %.4f", acceleration.x, acceleration.y, acceleration.z);
            ImGui::Text("Grav. force:   %.4f, %.4f, %.4f", force.x, force.y, force.z);
            ImGui::Text("Speed: %.5f  |  Kinetic energy: %.6f", speed, kinetic);
            ImGui::Text("Mass: %.4f  |  Radius: %.4f  |  Render radius: %.4f", selected.mass, selected.radius, selected.renderRadius);
            ImGui::TextWrapped("Live force and acceleration are derived from the current positions and masses.");

            ImGui::BeginDisabled(!simulationPaused);
            ImGui::Text("Safe editing (pause simulation first)");
            ImGui::DragFloat("Inspected mass", &selected.mass, 0.02f, 0.01f, 1000.0f, "%.4f");
            selected.mass = std::max(0.01f, selected.mass);
            ImGui::DragFloat3("Inspected position", glm::value_ptr(selected.position), 0.02f, -10000.0f, 10000.0f, "%.4f");
            ImGui::DragFloat3("Inspected velocity", glm::value_ptr(selected.velocity), 0.02f, -1000.0f, 1000.0f, "%.4f");
            ImGui::EndDisabled();

            ImGui::ColorEdit3("Inspected sphere color", glm::value_ptr(selected.color));
            ImGui::ColorEdit3("Inspected trail color", glm::value_ptr(selected.trailColor));

            if (ImGui::Button("Save inspected sphere to scratchpad"))
            {
                SpherePreset preset;
                std::snprintf(preset.label, sizeof(preset.label), "Sphere %d preset", selectedBody + 1);
                preset.mass = selected.mass;
                preset.radius = selected.radius;
                preset.position = selected.position;
                preset.velocity = selected.velocity;
                preset.color = selected.color;
                preset.trailColor = selected.trailColor;
                spherePresets.push_back(preset);
            }
            ImGui::SameLine();
            if (ImGui::Button("Remove inspected sphere"))
            {
                spheres.erase(spheres.begin() + selectedBody);
                if (static_cast<size_t>(selectedBody) < sphereTrails.size())
                    sphereTrails.erase(sphereTrails.begin() + selectedBody);
                if (spheres.empty()) selectedBody = -1;
                else selectedBody = std::min(selectedBody, static_cast<int>(spheres.size()) - 1);
            }
        }

        // One cohesive creation workflow, including both appearance controls.
        ImGui::Separator();
        ImGui::Text("Add Sphere");
        ImGui::InputText("Preset label", newPresetLabel, IM_ARRAYSIZE(newPresetLabel));
        ImGui::DragFloat("New mass", &newBodyMass, 0.05f, 0.01f, 1000.0f, "%.3f");
        ImGui::DragFloat3("New position (X, Y, Z)", glm::value_ptr(newBodyPosition), 0.05f);
        ImGui::DragFloat3("New velocity (X, Y, Z)", glm::value_ptr(newBodyVelocity), 0.05f);
        ImGui::ColorEdit3("New sphere color", glm::value_ptr(newBodyColor));
        ImGui::ColorEdit3("New trail color", glm::value_ptr(newBodyTrailColor));
        ImGui::ColorButton("Sphere preview", ImVec4(newBodyColor.r, newBodyColor.g, newBodyColor.b, 1.0f), ImGuiColorEditFlags_NoTooltip, ImVec2(28, 28));
        ImGui::SameLine();
        ImGui::ColorButton("Trail preview", ImVec4(newBodyTrailColor.r, newBodyTrailColor.g, newBodyTrailColor.b, 1.0f), ImGuiColorEditFlags_NoTooltip, ImVec2(28, 28));
        if (ImGui::Button("Add Sphere", ImVec2(-1.0f, 0.0f)))
        {
            const bool valid = std::isfinite(newBodyMass) && newBodyMass > 0.0f
                && std::isfinite(newBodyPosition.x) && std::isfinite(newBodyPosition.y) && std::isfinite(newBodyPosition.z)
                && std::isfinite(newBodyVelocity.x) && std::isfinite(newBodyVelocity.y) && std::isfinite(newBodyVelocity.z);
            if (valid)
            {
                SphereState newBody;
                newBody.mass = std::max(newBodyMass, 0.01f);
                newBody.radius = std::max(0.15f, std::min(0.8f, 0.2f + 0.08f * std::sqrt(newBody.mass)));
                newBody.renderRadius = newBody.radius;
                newBody.position = newBodyPosition;
                newBody.velocity = newBodyVelocity;
                newBody.color = newBodyColor;
                newBody.trailColor = newBodyTrailColor;
                spheres.push_back(newBody);
                sphereTrails.emplace_back(1, newBody.position);
                selectedBody = static_cast<int>(spheres.size()) - 1;
            }
            else ImGui::OpenPopup("Invalid sphere data");
        }
        if (ImGui::BeginPopup("Invalid sphere data"))
        {
            ImGui::Text("Mass must be positive and position/velocity must be finite.");
            ImGui::EndPopup();
        }
        if (ImGui::Button("Save Add Sphere draft to scratchpad"))
        {
            SpherePreset preset;
            std::snprintf(preset.label, sizeof(preset.label), "%s", newPresetLabel);
            preset.mass = std::max(newBodyMass, 0.01f);
            preset.position = newBodyPosition;
            preset.velocity = newBodyVelocity;
            preset.color = newBodyColor;
            preset.trailColor = newBodyTrailColor;
            spherePresets.push_back(preset);
        }

        // Scratchpad is managed in its own dialog so the main control panel stays compact.
        ImGui::Separator();
        ImGui::Text("Sphere presets: %d", static_cast<int>(spherePresets.size()));
        if (ImGui::Button("Open Sphere Scratchpad..."))
            showScratchpadWindow = true;

        if (showScratchpadWindow)
        {
            ImGui::SetNextWindowSize(ImVec2(520.0f, 600.0f), ImGuiCond_FirstUseEver);
            if (ImGui::Begin("Sphere Scratchpad", &showScratchpadWindow))
            {
                ImGui::Text("Saved sphere presets: %d", static_cast<int>(spherePresets.size()));
                ImGui::TextDisabled("Presets are temporary and remain available until cleared or the application closes.");
                ImGui::Separator();

                if (spherePresets.empty())
                    ImGui::TextDisabled("No presets saved yet. Save an inspected sphere or an Add Sphere draft.");

                for (size_t i = 0; i < spherePresets.size(); ++i)
                {
                    ImGui::PushID(static_cast<int>(i));
                    SpherePreset& preset = spherePresets[i];
                    if (ImGui::TreeNode("preset", "%s", preset.label))
                    {
                        ImGui::InputText("Label", preset.label, IM_ARRAYSIZE(preset.label));
                        ImGui::DragFloat("Mass", &preset.mass, 0.02f, 0.01f, 1000.0f);
                        ImGui::DragFloat("Radius", &preset.radius, 0.01f, 0.01f, 100.0f);
                        ImGui::DragFloat3("Position X/Y/Z", glm::value_ptr(preset.position), 0.02f);
                        ImGui::DragFloat3("Velocity X/Y/Z", glm::value_ptr(preset.velocity), 0.02f);
                        ImGui::ColorEdit3("Sphere color", glm::value_ptr(preset.color));
                        ImGui::ColorEdit3("Trail color", glm::value_ptr(preset.trailColor));
                        if (ImGui::Button("Paste into Add Sphere"))
                        {
                            newBodyMass = preset.mass;
                            newBodyPosition = preset.position;
                            newBodyVelocity = preset.velocity;
                            newBodyColor = preset.color;
                            newBodyTrailColor = preset.trailColor;
                            std::snprintf(newPresetLabel, sizeof(newPresetLabel), "%s", preset.label);
                        }
                        ImGui::SameLine();
                        if (ImGui::Button("Delete preset"))
                        {
                            spherePresets.erase(spherePresets.begin() + static_cast<std::ptrdiff_t>(i));
                            ImGui::TreePop();
                            ImGui::PopID();
                            break;
                        }
                        ImGui::TreePop();
                    }
                    ImGui::PopID();
                }

                ImGui::Separator();
                if (!spherePresets.empty())
                {
                    if (ImGui::Button("Delete all presets", ImVec2(-1.0f, 0.0f)))
                        ImGui::OpenPopup("Clear scratchpad?");
                }
                if (ImGui::BeginPopupModal("Clear scratchpad?", nullptr, ImGuiWindowFlags_AlwaysAutoResize))
                {
                    ImGui::Text("Delete every saved sphere preset? This cannot be undone.");
                    if (ImGui::Button("Delete all", ImVec2(120.0f, 0.0f)))
                    {
                        spherePresets.clear();
                        ImGui::CloseCurrentPopup();
                    }
                    ImGui::SameLine();
                    if (ImGui::Button("Cancel", ImVec2(120.0f, 0.0f)))
                        ImGui::CloseCurrentPopup();
                    ImGui::EndPopup();
                }
            }
            ImGui::End();
        }

        ImGui::Separator();
        ImGui::Text("Energy monitor");
        const EnergyState energy = calculateEnergy(spheres);
        ImGui::Text("Kinetic energy:   %.6f", energy.kinetic);
        ImGui::Text("Potential energy: %.6f", energy.potential);
        ImGui::Text("Total energy:     %.6f", energy.total);
        ImGui::TextWrapped("Energy uses the same softened gravitational potential as the force calculation.");
        ImGui::End();

        // Advance physics using a fixed timestep.
        if (!simulationPaused)
            simulationAccumulator += deltaTime * SIMULATION_SPEED;

        while (!simulationPaused && simulationAccumulator >= FIXED_TIMESTEP)
        {
            updateGravitationalPhysics(spheres, FIXED_TIMESTEP);

            for (size_t i = 0; i < spheres.size(); ++i)
            {
                sphereTrails[i].push_back(spheres[i].position);

                if (sphereTrails[i].size() > MAX_TRAIL_POINTS)
                    sphereTrails[i].erase(sphereTrails[i].begin());
            }

            simulationAccumulator -= FIXED_TIMESTEP;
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

        if (showTrails)
            renderTrails(trailShader, view, projection, spheres);

        shaderProgram.use();
        shaderProgram.setMat4("view", view);
        shaderProgram.setMat4("projection", projection);

        for (const auto& sphere : spheres)
            renderSphere(shaderProgram, sphereVAO, sphereIndices, sphere);

        // Draw ImGui last so the controls stay visible over the 3D scene.
        ImGui::Render();
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glDeleteVertexArrays(1, &sphereVAO);
    glDeleteBuffers(1, &sphereVBO);
    glDeleteBuffers(1, &sphereEBO);
    glDeleteVertexArrays(1, &trailVAO);
    glDeleteBuffers(1, &trailVBO);

    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();

    glfwTerminate();
    return 0;
}

void processInput(GLFWwindow* window)
{
    static bool f1WasPressed = false;
    const bool f1Pressed = glfwGetKey(window, GLFW_KEY_F1) == GLFW_PRESS;
    if (f1Pressed && !f1WasPressed)
    {
        cameraMouseMode = !cameraMouseMode;
        glfwSetInputMode(window, GLFW_CURSOR, cameraMouseMode ? GLFW_CURSOR_DISABLED : GLFW_CURSOR_NORMAL);
        firstMouse = true;
    }
    f1WasPressed = f1Pressed;

    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);

    if (!cameraMouseMode) return;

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
    // Rotate the camera only while camera mouse mode is enabled.
    if (!cameraMouseMode || (ImGui::GetCurrentContext() && ImGui::GetIO().WantCaptureMouse))
        return;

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
    if (!cameraMouseMode || (ImGui::GetCurrentContext() && ImGui::GetIO().WantCaptureMouse))
        return;

    camera.ProcessMouseScroll(static_cast<float>(yoffset));
}

void renderTrails(
    Shader& trailShader,
    const glm::mat4& view,
    const glm::mat4& projection,
    const std::vector<SphereState>& bodies)
{
    trailShader.use();
    trailShader.setMat4("view", view);
    trailShader.setMat4("projection", projection);

    glBindVertexArray(trailVAO);
    glBindBuffer(GL_ARRAY_BUFFER, trailVBO);
    glLineWidth(2.0f);

    for (size_t i = 0; i < sphereTrails.size() && i < bodies.size(); ++i)
    {
        if (sphereTrails[i].size() < 2)
            continue;

        trailShader.setVec3("trailColor", bodies[i].trailColor);

        glBufferSubData(
            GL_ARRAY_BUFFER,
            0,
            sphereTrails[i].size() * sizeof(glm::vec3),
            sphereTrails[i].data()
        );

        glDrawArrays(
            GL_LINE_STRIP,
            0,
            static_cast<GLsizei>(sphereTrails[i].size())
        );
    }

    glBindVertexArray(0);
}
