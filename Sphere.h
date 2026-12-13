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