#include "Gravity.h"

#include <cmath>

void calculateGravitationalForce(const std::vector<SphereState>& spheres, std::vector<glm::vec3>& forces)
{
    forces.assign(spheres.size(), glm::vec3(0.0f));

    for (size_t i = 0; i < spheres.size(); ++i)
    {
        for (size_t j = i + 1; j < spheres.size(); ++j)
        {
            const SphereState& a = spheres[i];
            const SphereState& b = spheres[j];

            const glm::vec3 direction = b.position - a.position;

            const float distanceSquared = glm::dot(direction, direction) + SOFTENING * SOFTENING;

            const float distance = std::sqrt(distanceSquared);
            const glm::vec3 normal = direction / distance;

            const float forceMagnitude = GRAVITATIONAL_CONSTANT * a.mass * b.mass / distanceSquared;
            const glm::vec3 force = normal * forceMagnitude;

            // Equal and opposite forces preserve total momentum.
            forces[i] += force;
            forces[j] -= force;
        }
    }
}

void updateGravitationalPhysics(std::vector<SphereState>& spheres, float dt)
{
    if (dt <= 0.0f)
        return;

    std::vector<glm::vec3> forces;
    std::vector<glm::vec3> oldAccelerations(spheres.size());

    calculateGravitationalForce(spheres, forces);

    // Semi-implicit Euler integration.
    
    //Current acceleration
    for (size_t i = 0; i < spheres.size(); ++i)
    {
        SphereState& sphere = spheres[i];

        if (sphere.mass <= 0.0f) continue;

        oldAccelerations[i] = forces[i] / spheres[i].mass;
    }

    // Update position
    for (size_t i = 0; i < spheres.size(); i++)
    {
        SphereState& sphere = spheres[i];

        if (sphere.mass <= 0.0f) continue;

        sphere.position += sphere.velocity * dt + 0.5f * oldAccelerations[i] * dt * dt;
    }

    // Calculate New acceleration
    calculateGravitationalForce(spheres, forces);

    // Update velocity
    for (size_t i = 0; i < spheres.size(); i++)
    {
        SphereState& sphere = spheres[i];

        if (sphere.mass <= 0.0f) continue;

        glm::vec3 newAcceleration = forces[i] / sphere.mass;
        sphere.velocity += 0.5f * (oldAccelerations[i] + newAcceleration) * dt;
    }
}
