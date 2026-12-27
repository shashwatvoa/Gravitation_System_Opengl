#pragma once

#include "Sphere.h"
#include <vector>

extern float GRAVITATIONAL_CONSTANT;
constexpr float SOFTENING = 0.05f;

struct EnergyState
{
    double kinetic = 0.0;
    double potential = 0.0;
    double total = 0.0;
};

void calculateGravitationalForce(
    const std::vector<SphereState>& spheres,
    std::vector<glm::vec3>& forces
);

void updateGravitationalPhysics(
    std::vector<SphereState>& spheres,
    float dt
);

EnergyState calculateEnergy(const std::vector<SphereState>& spheres);
