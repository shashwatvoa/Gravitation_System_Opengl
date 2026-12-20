# Implementation Roadmap

This is a proposed sequence, not a statement that these tasks are complete.

## Phase 1 — Stabilise renderer
- [ ] Verify clean Debug and Release x64 builds.
- [ ] Verify shader path handling and error reporting.
- [ ] Encapsulate VAO/VBO/EBO ownership and cleanup.
- [ ] Reuse one sphere mesh for all bodies.

## Phase 2 — Body model
- [ ] Add `SphereState.h` and document units.
- [ ] Validate mass/radius and inverse mass/inertia.
- [ ] Add `PhysicsSettings` and body collection.
- [ ] Render multiple states using position and quaternion orientation.

## Phase 3 — Integrate supplied rigid-sphere physics
- [ ] Separate physics from mesh/render code.
- [ ] Add quaternion rotation and constant-gravity integration.
- [ ] Add floor/wall contacts, restitution, friction, and sphere-sphere impulses.
- [ ] Add damping, sleep/wake behaviour, and tests.
- [ ] Resolve `MarchingCubes.h` and `shaderClass.h` references.
- [ ] Use fixed-step physics.

## Phase 4 — Improve collision robustness
- [ ] Recompute post-normal-impulse relative velocity before friction.
- [ ] Improve contact geometry and positional correction.
- [ ] Test resting stacks, multiple contacts, and high-speed impacts.
- [ ] Add substeps/continuous collision detection if tunnelling appears.
- [ ] Add broad-phase acceleration when body count requires it.

## Phase 5 — Mutual gravitation
The pasted code applies one constant gravity vector. It does not calculate pairwise Newtonian attraction. A separate N-body solver is required, based on:

`F_ij = G * m_i * m_j * (x_j - x_i) / |x_j - x_i|^3`

Define near-zero-distance softening and account for O(N²) direct evaluation.

## Phase 6 — Visualisation and UI
- [ ] Add space-time grid after coordinate and physical conventions are defined.
- [ ] Add body creation and property controls.
- [ ] Add pause/resume/reset and simulation speed.
- [ ] Display body count, frame time, and physics-step time.

## Definition of done
A feature is complete only after code is merged, documented, built in the supported configuration, and validated with reproducible tests.
