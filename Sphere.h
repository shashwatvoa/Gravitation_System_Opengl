#pragma once

#include <glm/glm.hpp>
#include <vector>
#include "Shader.h"

void createSphere(std::vector<float>& vertices, std::vector<unsigned int>& indices,
    float radius, int sectorCount, int stackCount,
    unsigned int& VAO, unsigned int& VBO, unsigned int& EBO);

struct SphereState
{
    glm::vec3 position = glm::vec3(0.0f);
    glm::vec3 velocity = glm::vec3(0.0f);

    float mass = 1.0f;
    float radius = 0.5f;
    float renderRadius = 0.5f;

    glm::vec3 color = glm::vec3(0.2f, 0.55f, 0.95f);
    glm::vec3 trailColor = glm::vec3(0.2f, 0.8f, 1.0f);
};

void renderSphere(Shader& shader, unsigned int VAO, const std::vector<unsigned int>& indices, const SphereState& state);
