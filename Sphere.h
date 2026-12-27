#pragma once
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <vector>
#include <iostream>
#include "Shader.h"
#include <glm/gtx/quaternion.hpp>

void createSphere(std::vector<float>& vertices, std::vector<unsigned int>& indices,
    float radius, int sectorCount, int stackCount,
    unsigned int& VAO, unsigned int& VBO, unsigned int& EBO);

struct SphereState {
    glm::vec3 position = glm::vec3(0.0f, 10.0f, 0.0f);
    glm::vec3 velocity = glm::vec3(0.0f, 0.0f, 0.0f);
    float mass = 1.0f;
    float radius = 1.0f;

    glm::vec3 angularVelocity = glm::vec3(0.0f); // Radian per second
    glm::quat orientation = glm::quat(1, 0, 0, 0);

    float inertia;
    float invInertia;

    bool isSleeping = false;
    float sleepTimer = 0.0f;
};

const glm::vec3 gravity = glm::vec3(0.0f, -9.81f, 0.0f);

void updateSpherePhysics(SphereState& state, float deltaTime);

void renderSphere(Shader& shader, unsigned int VAO, const std::vector<unsigned int>& indices, const SphereState& state);

bool checkSphereCollisionRotation(const SphereState& a, const SphereState& b, float restitution = 0.8f, float friction = 0.5f);

void resolveSphereCollision(SphereState& a, SphereState& b);

void resolveSphereVelocity(SphereState& a, SphereState& b);

void handleSphereCollision(SphereState& a, SphereState& b);

void updateAllSpherePhysics(std::vector<SphereState>& spheres, float dt);

void initSphere(SphereState& s);

void integrateRotation(SphereState& state, float dt);