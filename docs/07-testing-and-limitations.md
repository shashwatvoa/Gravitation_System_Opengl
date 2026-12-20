# Testing and Limitations

## Current renderer checks
- GLFW initialisation and window failure paths.
- GLAD initialisation after context creation.
- Depth testing and visible sphere geometry.
- Non-zero index count and correct vertex attribute layout.
- Framebuffer resize updates viewport.
- Keyboard, mouse, and scroll controls.
- Shader files load from expected working directory.
- VAO/VBO/EBO resources are released.

## Proposed physics test matrix
| Scenario | Expected behaviour |
|---|---|
| Sphere dropped on floor | Centre remains at least one radius above floor after resolution |
| Vertical floor impact | Normal velocity responds according to restitution |
| Sliding contact | Tangential speed decreases through friction |
| Off-centre impact | Angular velocity changes |
| Two approaching spheres | They separate and receive opposing impulses |
| Separating spheres | No attractive normal impulse is added |
| Unequal masses | Lighter body receives larger velocity change |
| Low-speed resting body | Eventually sleeps |
| Collision with sleeping body | Relevant bodies wake |
| Invalid mass/radius | Rejected or handled by explicit static-body rules |
| Frame-time spike | Fixed-step simulation remains bounded/stable |

## Limitations
The supplied solver is an initial educational rigid-sphere solver, not a production physics engine. Direct all-pairs checks are O(N²); variable timesteps can destabilise collisions; contact geometry is approximate; scalar inertia only suits uniform spheres; damping/sleep thresholds are tuning constants; bounds are hard-coded; fast bodies may tunnel; and mutual Newtonian gravity is absent.

## Integration risks
The pasted sample references `MarchingCubes.h` (not found in the inspected tree), `shaderClass.h` (repository filename is `Shader.h`), a `SphereState` definition, and a `gravity` variable not included in the excerpt. These must be reconciled before compilation.

## Physics done criteria
- New source/header files are in the Visual Studio project.
- Debug and Release x64 builds pass.
- Deterministic tests cover plane and sphere contacts.
- Invalid physical parameters are handled.
- Rendering uses physics position and quaternion orientation.
- Documentation matches the merged and tested code.
