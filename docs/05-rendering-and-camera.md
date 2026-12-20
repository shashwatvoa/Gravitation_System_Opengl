# Rendering and Camera

## Sphere buffers
The sphere is stored in indexed GPU buffers: VAO records vertex attribute configuration, VBO stores interleaved vertex data, and EBO stores triangle indices. Vertex data contains position, normal, and texture coordinates. The current fragment shader outputs a constant blue colour; it does not currently use the passed normal or texture coordinate for lighting/texturing.

## Shader interface
The vertex shader expects `model`, `view`, and `projection` matrices. `Shader.h` provides uniform setters such as `setMat4` and `setVec3`; it loads shader source from relative file paths at construction.

## Camera coordinate frame
- `Position`: camera world-space location.
- `Front`: direction the camera looks.
- `Up`: camera's current upward direction.
- `Right`: camera's local right direction.
- `WorldUp`: reference up vector used to rebuild the camera basis.

Yaw and pitch produce Front. The code then computes `Right = normalize(cross(Front, WorldUp))` and `Up = normalize(cross(Right, Front))`. The view matrix uses `glm::lookAt(Position, Position + Front, Up)`.

## Controls
| Input | Action |
|---|---|
| W / S | Move forward / backward |
| A / D | Move left / right |
| Mouse | Look around (yaw/pitch) |
| Mouse wheel | Zoom by changing field of view |
| Escape | Close application |

The cursor is disabled/captured. Camera movement is scaled by `MovementSpeed * deltaTime`.

## Physics-driven rendering
The supplied `renderSphere` builds a model matrix from body translation and quaternion orientation. Once integrated, replace the demonstration-only timed Y rotation with each body's physical transform. Reuse one sphere mesh for multiple bodies and draw it once per body with a different model matrix.
