#define GLM_ENABLE_EXPERIMENTAL

#include "Sphere.h"
#include <cmath>
#include <iostream>
#include <algorithm>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <stb/stb_image.h>
#include <glm/gtc/matrix_transform.hpp>
#include <vector>
#include "Shader.h"
#include <glm/gtx/quaternion.hpp>

#define M_PI 3.14159265358979323846

void createSphere(std::vector<float>& vertices, std::vector<unsigned int>& indices,
    float radius, int sectorCount, int stackCount,
    unsigned int& VAO, unsigned int& VBO, unsigned int& EBO)
{
    float x, y, z, xy;
    float nx, ny, nz, lengthInv = 1.0f / radius;
    float s, t;

    float sectorStep = 2 * M_PI / sectorCount;
    float stackStep = M_PI / stackCount;
    float sectorAngle, stackAngle;

    for (int i = 0; i <= stackCount; ++i) {
        stackAngle = M_PI / 2 - i * stackStep;
        xy = radius * cosf(stackAngle);
        z = radius * sinf(stackAngle);

        for (int j = 0; j <= sectorCount; ++j) {
            sectorAngle = j * sectorStep;

            x = xy * cosf(sectorAngle);
            y = xy * sinf(sectorAngle);

            vertices.push_back(x);
            vertices.push_back(y);
            vertices.push_back(z);

            nx = x * lengthInv;
            ny = y * lengthInv;
            nz = z * lengthInv;

            vertices.push_back(nx);
            vertices.push_back(ny);
            vertices.push_back(nz);

            s = (float)j / sectorCount;
            t = (float)i / stackCount;

            vertices.push_back(s);
            vertices.push_back(t);
        }
    }

    unsigned int k1, k2;

    for (int i = 0; i < stackCount; ++i) {
        k1 = i * (sectorCount + 1);
        k2 = k1 + sectorCount + 1;

        for (int j = 0; j < sectorCount; ++j, ++k1, ++k2) {
            if (i != 0) {
                indices.push_back(k1);
                indices.push_back(k2);
                indices.push_back(k1 + 1);
            }

            if (i != (stackCount - 1)) {
                indices.push_back(k1 + 1);
                indices.push_back(k2);
                indices.push_back(k2 + 1);
            }
        }
    }

    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &EBO);

    glBindVertexArray(VAO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float), vertices.data(), GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(unsigned int), indices.data(), GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6 * sizeof(float)));
    glEnableVertexAttribArray(2);

    glBindVertexArray(0);
}

void renderSphere(Shader& shader, unsigned int VAO, const std::vector<unsigned int>& indices, const SphereState& state)
{
    glm::mat4 model = glm::translate(glm::mat4(1.0f), state.position);

    model *= glm::mat4_cast(state.orientation);
    model = glm::scale(model, glm::vec3(state.renderRadius / 0.5f));

    shader.setMat4("model", model);

    glBindVertexArray(VAO);
    glDrawElements(GL_TRIANGLES, (GLsizei)indices.size(), GL_UNSIGNED_INT, 0);

    glBindVertexArray(0);
}

void initSphere(SphereState& s)
{
    float I = (2.0f / 5.0f) * s.mass * s.radius * s.radius;
    s.inertia = I;
    s.invInertia = (I > 0.0f) ? 1.0f / I : 0.0f;
}

void integrateRotation(SphereState& s, float dt)
{
    glm::quat omegaQuat(0.0f, s.angularVelocity.x, s.angularVelocity.y, s.angularVelocity.z);
    glm::quat dq = 0.5f * s.orientation * omegaQuat;

    s.orientation += dq * dt;
    s.orientation = glm::normalize(s.orientation);
}

void updateSpherePhysics(SphereState& s, float dt)
{
    if (s.isSleeping) return;

    s.position += s.velocity * dt;
    integrateRotation(s, dt);
}

bool resolveSphereCollisionRotation(SphereState& a, SphereState& b, float restitution, float friction)
{
    glm::vec3 diff = a.position - b.position;
    float dist = glm::length(diff);

    if (dist < 1e-6f) return false;

    float penetration = (a.radius + b.radius) - dist;
    if (penetration <= 0.0f) return false;

    glm::vec3 normal = diff / dist;
    float totalInvMass = 1.0f / a.mass + 1.0f / b.mass;

    if (totalInvMass <= 0.0f) return false;

    const float slop = 0.01f;
    const float percent = 0.8f;

    // Positional correction
    float correctionMagnitude = std::max(penetration - slop, 0.0f) / totalInvMass * percent;
    glm::vec3 correction = correctionMagnitude * normal;

    a.position += correction / a.mass;
    b.position -= correction / b.mass;

    glm::vec3 contactPoint = a.position - normal * (a.radius - penetration * 0.5f);
    glm::vec3 ra = contactPoint - a.position;
    glm::vec3 rb = contactPoint - b.position;

    // Contact point velocity
    glm::vec3 va = a.velocity + glm::cross(a.angularVelocity, ra);
    glm::vec3 vb = b.velocity + glm::cross(b.angularVelocity, rb);
    glm::vec3 relativeVelocity = va - vb;

    // Normal impulse
    float velocityAlongNormal = glm::dot(relativeVelocity, normal);

    if (velocityAlongNormal < 0.0f) {
        glm::vec3 raXn = glm::cross(ra, normal);
        float termA = glm::dot(glm::cross(a.invInertia * raXn, ra), normal);

        glm::vec3 rbXn = glm::cross(rb, normal);
        float termB = glm::dot(glm::cross(b.invInertia * rbXn, rb), normal);

        float denominator = termA + termB + totalInvMass;
        if (denominator <= 1e-6f) return false;

        float normalImpulseMagnitude = -(1.0f + restitution) * velocityAlongNormal / denominator;
        glm::vec3 impulse = normalImpulseMagnitude * normal;

        a.velocity += impulse / a.mass;
        b.velocity -= impulse / b.mass;

        a.angularVelocity += a.invInertia * glm::cross(ra, impulse);
        b.angularVelocity -= b.invInertia * glm::cross(rb, impulse);

        // Tangential friction impulse
        glm::vec3 tangentVel = relativeVelocity - velocityAlongNormal * normal;

        if (glm::length(tangentVel) > 1e-6f) {
            glm::vec3 tangentDir = glm::normalize(tangentVel);
            float vt = glm::dot(relativeVelocity, tangentDir);

            glm::vec3 raXta = glm::cross(ra, tangentDir);
            glm::vec3 rbXtb = glm::cross(rb, tangentDir);

            float tangentDenom = totalInvMass +
                a.invInertia * glm::dot(raXta, raXta) +
                b.invInertia * glm::dot(rbXtb, rbXtb);

            if (tangentDenom <= 1e-6f) return true;

            float jt = -vt / tangentDenom;
            jt = glm::clamp(jt, -friction * normalImpulseMagnitude, friction * normalImpulseMagnitude);

            glm::vec3 frictionImpulse = jt * tangentDir;

            a.velocity += frictionImpulse / a.mass;
            b.velocity -= frictionImpulse / b.mass;

            a.angularVelocity += a.invInertia * glm::cross(ra, frictionImpulse);
            b.angularVelocity -= b.invInertia * glm::cross(rb, frictionImpulse);
        }
    }

    return true;
}

// For Test
bool resolveSphereFloorCollision(SphereState& s, float floorY, float restitution, float friction)
{
    float penetration = floorY - (s.position.y - s.radius);
    if (penetration <= 0.0f) return false;

    s.position.y += penetration;

    glm::vec3 normal(0.0f, 1.0f, 0.0f);
    glm::vec3 contactPoint = s.position - normal * s.radius;
    glm::vec3 r = contactPoint - s.position;

    // Contact point velocity
    glm::vec3 contactVelocity = s.velocity + glm::cross(s.angularVelocity, r);
    float velocityAlongNormal = glm::dot(contactVelocity, normal);

    if (velocityAlongNormal < 0.0f) {
        glm::vec3 rXn = glm::cross(r, normal);

        float denominator = 1.0f / s.mass + s.invInertia * glm::dot(rXn, rXn);
        if (denominator <= 1e-6f) return true;

        float j = -(1.0f + restitution) * velocityAlongNormal / denominator;
        glm::vec3 impulse = j * normal;

        s.velocity += impulse / s.mass;
        s.angularVelocity += s.invInertia * glm::cross(r, impulse);

        // Floor friction
        contactVelocity = s.velocity + glm::cross(s.angularVelocity, r);

        glm::vec3 tangentVelocity = contactVelocity - glm::dot(contactVelocity, normal) * normal;

        if (glm::length(tangentVelocity) > 1e-6f) {
            glm::vec3 tangentDir = glm::normalize(tangentVelocity);
            glm::vec3 rXt = glm::cross(r, tangentDir);

            float tangentDenom = 1.0f / s.mass + s.invInertia * glm::dot(rXt, rXt);

            if (tangentDenom > 1e-6f) {
                float jt = -glm::dot(contactVelocity, tangentDir) / tangentDenom;
                jt = glm::clamp(jt, -friction * j, friction * j);

                glm::vec3 frictionImpulse = jt * tangentDir;

                s.velocity += frictionImpulse / s.mass;
                s.angularVelocity += s.invInertia * glm::cross(r, frictionImpulse);
            }
        }
    }

    s.isSleeping = false;
    s.sleepTimer = 0.0f;

    return true;
}

void handleSphereCollision(SphereState& a, SphereState& b)
{
    if (resolveSphereCollisionRotation(a, b, 0.95f, 0.3f)) {
        a.isSleeping = false;
        b.isSleeping = false;
        a.sleepTimer = 0.0f;
        b.sleepTimer = 0.0f;
    }
}

 
void updateAllSpherePhysics(std::vector<SphereState>& spheres, float dt)
{
    const float floorY = -1.0f;

    for (auto& s : spheres) {
        updateSpherePhysics(s, dt);
        //resolveSphereFloorCollision(s, floorY, 0.8f, 0.7f);
    }

    for (size_t i = 0; i < spheres.size(); i++) {
        for (size_t j = i + 1; j < spheres.size(); j++) {
            handleSphereCollision(spheres[i], spheres[j]);
        }
    }
}
