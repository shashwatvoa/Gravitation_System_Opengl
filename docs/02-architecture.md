# Architecture

## Current runtime
1. Initialise GLFW and create an OpenGL 3.3 Core window.
2. Make the context current, register framebuffer/mouse/scroll callbacks, and load GL functions with GLAD.
3. Enable depth testing and construct the shader from `default.vert` and `default.frag`.
4. Generate one sphere mesh and upload interleaved vertices and indices.
5. Each frame: calculate `deltaTime`, process input, clear buffers, calculate model/view/projection matrices, draw the sphere, swap buffers, and poll events.
6. Delete VAO/VBO/EBO resources and terminate GLFW.

## Current file responsibilities
| File | Responsibility |
|---|---|
| `main.cpp` | Application setup, frame loop, callbacks, one-sphere draw |
| `Camera.h/.cpp` | Camera basis, view matrix, keyboard/mouse/zoom |
| `Sphere.h/.cpp` | Sphere mesh generation and GPU buffer setup |
| `Shader.h` | Shader loading, compilation, linking, uniform setters |
| `Shader.cpp` | Includes `Shader.h`; implementation is inline in header |
| `default.vert` | Vertex attributes and model/view/projection transform |
| `default.frag` | Constant blue fragment colour |

## Recommended physics separation
Keep these concerns independent:
- `SphereMesh`: shared immutable geometry and GPU buffers.
- `SphereState`: per-body position, velocity, orientation, angular velocity, mass, radius, inertia, sleep state.
- `PhysicsWorld`: body collection, gravity settings, time stepping, bounds.
- `CollisionSolver`: sphere-plane and sphere-sphere contact response.
- `Renderer`: draws each state using a model matrix.
- `Camera`: remains independent of simulation state.

## Proposed physics frame
Use a fixed-step accumulator for physics; then render all bodies from their latest (or interpolated) states. Conceptual order: input → fixed physics steps → collision resolution → model matrices → draw → swap/poll.

The vertex shader currently computes `projection * view * model * vec4(aPos, 1.0)`. Model transforms local sphere coordinates into world space; view applies the camera; projection applies perspective.
