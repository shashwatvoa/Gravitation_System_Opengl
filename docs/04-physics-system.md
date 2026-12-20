# Physics System — Supplied Code and Integration Design

## Status
**Proposed / not integrated.** The current repository's `Sphere.cpp` contains sphere mesh generation. The pasted code adds rigid-sphere physics, but is not connected to `main.cpp` or the Visual Studio project.

## Mesh generation
`createSphere` generates a latitude/longitude sphere using stack and sector subdivisions. Each vertex contains 8 floats: position (3), normal (3), texture coordinates (2). Attribute locations are 0, 1, and 2 with an 8-float stride. It uploads indexed triangles to VAO/VBO/EBO. This function already exists in the repository; do not duplicate it.

## Expected body state
The sample assumes a `SphereState` containing position, velocity, quaternion orientation, angular velocity, mass, radius, inertia, inverse inertia, sleeping flag, and sleep timer. For a uniform solid sphere it uses:

`I = (2/5) * mass * radius * radius`

A scalar inertia is appropriate for a uniform sphere; arbitrary shapes require an inertia tensor.

## Rotation
`integrateRotation` forms a pure quaternion from angular velocity, computes `dq = 0.5 * orientation * omegaQuaternion`, advances orientation by `dq * dt`, and normalises it. The integration must define whether angular velocity is world-space or body-local and keep quaternion multiplication order consistent.

## Linear motion and gravity
`updateSpherePhysics` performs semi-implicit Euler-style updates:

`velocity += gravity * dt`
`position += velocity * dt`

The pasted excerpt does not define `gravity`. This is constant acceleration (such as downward floor gravity), not mutual Newtonian attraction between bodies.

## Static contacts
The sample uses a floor at y=0 and axis-aligned bounds x,z ∈ [-50,50]. It corrects sphere penetration, calculates contact velocity as `v + cross(angularVelocity, r)`, then applies a normal impulse using restitution and a tangential friction impulse clamped by `|jt| <= friction * jn`. Sample constants: plane restitution 0.5, floor/wall friction 0.6.

## Sphere-sphere contacts
`resolveSphereCollisionRotation` detects overlap from centre distance and radii, applies inverse-mass-weighted positional correction, calculates contact velocities including angular terms, then applies normal and friction impulses. The wrapper uses restitution 0.8 and friction 1.0, and wakes both bodies after collision.

## Sleeping
Linear and angular speed thresholds are 0.05; the sample sleeps a body after 1 second below both thresholds. It zeros both velocities and wakes bodies when motion resumes or a collision occurs.

## Pair loop and complexity
`updateAllSpherePhysics` updates every sphere and checks each unique pair with nested loops. This is O(N²); it is a reasonable first implementation for small body counts. A spatial grid or another broad-phase structure is needed as N grows.

## Required integration work
1. Define `SphereState` in a new header.
2. Put gravity and bounds in an explicit `PhysicsSettings` / `PhysicsWorld` owner.
3. Remove or justify `MarchingCubes.h`: it was not present in the inspected repository tree and is not used by the pasted functions.
4. Change `shaderClass.h` to the repository's `Shader.h`, or standardise naming.
5. Reuse the existing `createSphere`; do not maintain duplicate mesh generators.
6. Move physics functions into a physics source/header separate from rendering.
7. Add body storage, update calls, and per-body rendering to the main loop.
8. Add new source/header files to `OpenGL.vcxproj` and filters where required.
9. Validate positive mass/radius and define static-body inverse-mass rules.
10. Use a fixed physics timestep or accumulator.

## Caveats to address
- The sample divides by mass; zero/negative mass must be rejected or explicitly treated as an immovable body.
- Validate radius, sector count, and stack count in mesh generation; define whether output vectors are cleared before reuse.
- Recompute relative contact velocity after the normal impulse before deriving friction for a more consistent sequential impulse solve.
- The contact point and positional correction are approximate; test off-centre impacts and deep overlap.
- Damping, sleep thresholds, and hard-coded bounds should become configurable.
- Fast bodies may tunnel without substeps or continuous collision detection.
- Scalar inverse inertia is specific to spheres.
- `renderSphere` sets a model matrix only; shader use and view/projection uniforms remain the caller's responsibility.

## Suggested API boundary
`initSphere`, `updateSpherePhysics`, `resolveSphereCollisionRotation`, `updateAllSpherePhysics`, and `renderSphere`. Keep physics independent of OpenGL: simulation updates state, renderer consumes it.
