#include "Gravity.h"
#include <glm/glm.hpp>
#include <vector>
#include <cmath>

const float GAVITATIONAL_CONSTANT = 10.0f;
const float SOFTENING = 0.05f;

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
		}
	}
}