# Gravitation System OpenGL — Overview

## Purpose
A C++ real-time 3D simulation project using OpenGL, GLFW, GLAD, GLM, and GLSL. Its longer-term scope includes rigid-body collisions, rotational dynamics, mutual gravitational interactions, and space-time visualisation.

## Verified status on 20 December 2026
The inspected `main` branch contains a GLFW/OpenGL 3.3 Core application, GLAD loading, a movable camera, a UV-style sphere mesh generator, VAO/VBO/EBO setup, GLSL shaders, and a Visual Studio x64 project. The current `main.cpp` draws one sphere and rotates its model matrix using elapsed time. It does not yet run the supplied multi-body physics loop.

## Proposed physics sample
The separately supplied code adds solid-sphere inertia, quaternion rotation integration, constant gravity, floor/wall contact response, restitution and friction impulses, sphere-sphere collision response, damping, and sleeping. These functions are **proposed, not integrated**.

The sample is not a complete N-body gravitation system: its `gravity` is a shared acceleration vector, not pairwise Newtonian attraction.

## Stack
- C++ and MSVC v143
- OpenGL 3.3 Core and GLSL
- GLFW for window/input
- GLAD for OpenGL loading
- GLM for vector, matrix, and quaternion math
- stb_image for image loading
- Visual Studio solution, x64 only in the inspected configuration

## Documentation
- [Architecture](02-architecture.md)
- [Build and run](03-getting-started.md)
- [Physics sample and integration](04-physics-system.md)
- [Rendering and camera](05-rendering-and-camera.md)
- [Roadmap](06-integration-roadmap.md)
- [Testing and limitations](07-testing-and-limitations.md)

Use **implemented**, **proposed**, and **planned** precisely. A proposed feature becomes implemented only after it is merged and tested.
