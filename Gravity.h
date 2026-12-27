#pragma once

#include "Sphere.h"
#include <vector>

void calculateGravitationalForce(const std::vector<SphereState>& spheres, std::vector<glm::vec3>& forces);

void updateGravitationalPhysics(std::vector<SphereState>& spheres, float dt);