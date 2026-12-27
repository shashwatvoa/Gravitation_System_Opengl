#include "Gravity.h"
#include <glm/glm.hpp>
#include <vector>
#include <cmath>

const float GAVITATIONAL_CONSTANT = 10.0f;

void calculateGravitationalForce(const std::vector<SphereState>& spheres, std::vector<glm::vec3>& forces)
{
	forces.assign(spheres.size(), glm::vec3(0.0f));

	for (size_t i = 0; i < spheres.size(); i++)
	{
		for (size_t j = i + 1; j < spheres.size(); j++)
		{
			const SphereState& a = spheres[i];
			const SphereState& b = spheres[j];

			glm::vec3 direction = b.position - a.position;

			float distanceSquared = glm::dot(direction, direction) + SOFTENING * SOFTENING;
			float distance = std::sqrt(distanceSquared);

			glm::vec3 normal = direction / distance;

			float forceMagnitude = GAVITATIONAL_CONSTANT * a.mass * b.mass / distanceSquared;

			glm::vec3 force = normal * forceMagnitude;

			forces[i] += force;
			forces[j] -= force;

		}
	}
}

void updateGravitationalPhysics(std::vector<SphereState>& spheres, float dt)
{
	if (dt <= 0.0f) return;
	
	std::vector<glm::vec3> forces;

	calculateGravitationalForce(spheres, forces);

	for (size_t i = 0; i < spheres.size(); i++)
	{
		SphereState& s = spheres[i];

		if (s.isSleeping || s.mass <= 0.0f) continue;

		glm::vec3 acceleration = forces[i] / s.mass;

		s.velocity += acceleration * dt;
		s.position += s.velocity * dt;

		integrateRotation(s, dt);
	}
}