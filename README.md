> **🚧 Project Under Development**
>
> This project is under active development. Planned features include collision response, rotational dynamics, mutual gravitational interactions, a space-time grid, and complete technical documentation.
>
> **Expected completion date stated by the project:** 15 January 2027
>
> # 🌌 Gravitational System (OpenGL)
>
> A C++ and OpenGL 3D simulation project using GLFW, GLAD, GLM, and GLSL.
>
> ## Documentation
>
> Start with [Project Overview](docs/01-overview.md):
> - [Architecture](docs/02-architecture.md)
> - [Build and Run](docs/03-getting-started.md)
> - [Physics System and Proposed Integration](docs/04-physics-system.md)
> - [Rendering and Camera](docs/05-rendering-and-camera.md)
> - [Implementation Roadmap](docs/06-integration-roadmap.md)
> - [Testing and Limitations](docs/07-testing-and-limitations.md)
>
> **Implementation status:** the inspected main branch contains the OpenGL window, camera, sphere mesh generation, and basic sphere rendering. The supplied rigid-sphere physics code is documented as proposed work; it is not yet connected to the main loop.
>
> ## Current features
> - OpenGL 3.3 Core rendering
> - GLFW window and input management
> - GLAD function loading
> - GLM vector and matrix operations
> - Camera movement, mouse look, and zoom
> - Indexed sphere mesh generation and rendering
>
> ## Requirements
> - Visual Studio 2022 or newer
> - Desktop development with C++ workload
> - MSVC v143 and Windows 10/11 SDK
> - x64 configuration
>
> ## Build on Windows
> 1. Install Visual Studio with Desktop development with C++.
> 2. Ensure v143 build tools and Windows SDK are installed.
> 3. Clone the repository and open `OpenGL.sln`.
> 4. Select x64 and Debug or Release.
> 5. Build using **Build → Build Solution**.
> 6. Run `Gravitation_OpenGL`.
>
> Do not select Win32/x86: the committed GLFW library contains x86-64 objects. Run from the repository root because shader files are loaded using relative paths.
>
> ## Upcoming physics work
> The separately supplied code covers solid-sphere inertia, quaternion rotation, constant gravity, plane contacts, friction/restitution impulses, sphere-sphere collision response, and sleeping. See [Physics System](docs/04-physics-system.md) for its dependencies, caveats, and integration plan. These features are not implemented until merged and tested.
>