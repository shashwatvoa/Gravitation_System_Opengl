#pragma once

#include "Sphere.h"
#include <vector>

constexpr float GRAVITATIONAL_CONSTANT = 10.0f;
constexpr float SOFTENING = 0.05f;

void calculateGravitationalForce(const std::vector<SphereState>& spheres, std::vector<glm::vec3>& forces);

void updateGravitationalPhysics(std::vector<SphereState>& spheres, float dt);