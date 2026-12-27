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
    glm::vec3 position = glm::vec3(0.0f);
    float radius = 0.5f;
    float renderRadius = 0.5f;

    // Existing physics values for collision and rotation
    glm::vec3 velocity = glm::vec3(0.0f);
    float mass = 1.0f;

    glm::vec3 angularVelocity = glm::vec3(0.0f);
    glm::quat orientation = glm::quat(1, 0, 0, 0);

    float inertia = 0.0f;
    float invInertia = 0.0f;

    // Real SI physics values
    glm::dvec3 physicsPositionMeters = glm::dvec3(0.0);
    glm::dvec3 physicsVelocityMps = glm::dvec3(0.0);
    double physicalMassKg = 1.0;
    double physicalRadiusMeters = 1.0;

    bool isSleeping = false;
    float sleepTimer = 0.0f;
};

void updateSpherePhysics(SphereState& state, float deltaTime);

void renderSphere(Shader& shader, unsigned int VAO, const std::vector<unsigned int>& indices, const SphereState& state);

bool checkSphereCollisionRotation(const SphereState& a, const SphereState& b, float restitution = 0.8f, float friction = 0.5f);

void resolveSphereCollision(SphereState& a, SphereState& b);

void resolveSphereVelocity(SphereState& a, SphereState& b);

void handleSphereCollision(SphereState& a, SphereState& b);

void updateAllSpherePhysics(std::vector<SphereState>& spheres, float dt);

void initSphere(SphereState& s);

void integrateRotation(SphereState& state, float dt);