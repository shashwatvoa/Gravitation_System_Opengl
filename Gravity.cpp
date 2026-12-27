#include "Gravity.h"

#include <cmath>

float GRAVITATIONAL_CONSTANT = 10.0f;

void calculateGravitationalForce(
    const std::vector<SphereState>& spheres,
    std::vector<glm::vec3>& forces)
{
    forces.assign(spheres.size(), glm::vec3(0.0f));

    // Every unique pair interacts, so this naturally supports N bodies.
    for (size_t i = 0; i < spheres.size(); ++i)
    {
        for (size_t j = i + 1; j < spheres.size(); ++j)
        {
            const SphereState& a = spheres[i];
            const SphereState& b = spheres[j];

            if (a.mass <= 0.0f || b.mass <= 0.0f)
                continue;

            const glm::vec3 direction = b.position - a.position;
            const float distanceSquared =
                glm::dot(direction, direction) + SOFTENING * SOFTENING;

            const float distance = std::sqrt(distanceSquared);
            const glm::vec3 normal = direction / distance;

            const float forceMagnitude =
                GRAVITATIONAL_CONSTANT * a.mass * b.mass / distanceSquared;

            const glm::vec3 force = normal * forceMagnitude;

            // Newton's third law: equal and opposite pair forces.
            forces[i] += force;
            forces[j] -= force;
        }
    }
}

void updateGravitationalPhysics(
    std::vector<SphereState>& spheres,
    float dt)
{
    if (dt <= 0.0f)
        return;

    std::vector<glm::vec3> forces;
    std::vector<glm::vec3> oldAccelerations(spheres.size(), glm::vec3(0.0f));

    // Velocity Verlet: acceleration at the old positions.
    calculateGravitationalForce(spheres, forces);

    for (size_t i = 0; i < spheres.size(); ++i)
    {
        if (spheres[i].mass > 0.0f)
            oldAccelerations[i] = forces[i] / spheres[i].mass;
    }

    // Update positions using old velocity and old acceleration.
    for (size_t i = 0; i < spheres.size(); ++i)
    {
        SphereState& sphere = spheres[i];

        if (sphere.mass <= 0.0f)
            continue;

        sphere.position += sphere.velocity * dt
            + 0.5f * oldAccelerations[i] * dt * dt;
    }

    // Recalculate acceleration at the new positions.
    calculateGravitationalForce(spheres, forces);

    // Complete the velocity update using the average acceleration.
    for (size_t i = 0; i < spheres.size(); ++i)
    {
        SphereState& sphere = spheres[i];

        if (sphere.mass <= 0.0f)
            continue;

        const glm::vec3 newAcceleration = forces[i] / sphere.mass;
        sphere.velocity += 0.5f
            * (oldAccelerations[i] + newAcceleration) * dt;
    }
}

EnergyState calculateEnergy(const std::vector<SphereState>& spheres)
{
    EnergyState energy;

    // Kinetic energy: sum(1/2 * m * v^2).
    for (const SphereState& sphere : spheres)
    {
        if (sphere.mass <= 0.0f)
            continue;

        energy.kinetic += 0.5 * static_cast<double>(sphere.mass)
            * static_cast<double>(glm::dot(sphere.velocity, sphere.velocity));
    }

    // Potential energy: count each unique pair exactly once.
    // This softened potential matches the force law used above.
    for (size_t i = 0; i < spheres.size(); ++i)
    {
        for (size_t j = i + 1; j < spheres.size(); ++j)
        {
            const SphereState& a = spheres[i];
            const SphereState& b = spheres[j];

            if (a.mass <= 0.0f || b.mass <= 0.0f)
                continue;

            const glm::vec3 difference = b.position - a.position;
            const double softenedDistance = std::sqrt(
                static_cast<double>(glm::dot(difference, difference))
                + static_cast<double>(SOFTENING) * SOFTENING
            );

            energy.potential -=
                static_cast<double>(GRAVITATIONAL_CONSTANT)
                * a.mass * b.mass / softenedDistance;
        }
    }

    energy.total = energy.kinetic + energy.potential;
    return energy;
}
