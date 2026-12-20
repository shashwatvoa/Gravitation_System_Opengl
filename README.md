> **🚧 Project Under Development**
>
> This project is currently under active development. The following features and improvements are planned for the complete release.
>
> **Expected Completion Date: 15 January 2027**
>
> **Planned Features**
> - **Collision System:** Realistic collision detection and response between celestial bodies.
> - **Rotational Dynamics:** Simulation of angular velocity, rotation, and collision-induced rotational effects.
> - **Gravitational System:** Physics-based gravitational interactions between multiple celestial bodies.
> - **Space-Time Grid:** A visual representation of the curvature of space-time influenced by massive objects influence.
> - **Complete Documentation:** Proper technical documentation covering architecture, physics implementation, rendering, controls, and setup instructions.

# 🌌 Gravitational System (OpenGL)

A simple gravitational simulation built using **OpenGL**, **GLFW**, **GLM**, and **GLAD** in C++.
This project visualises basic gravitational interactions using modern OpenGL.

---

## 🚀 Features

- OpenGL-based rendering
- GLFW window/context management
- GLAD for OpenGL function loading
- Simple gravitational system simulation
- GLM library for vectors, matrices, and transformations

---

## 🛠️ Requirements

To build and run this project, you need:

- **Visual Studio 2022 or newer**
- **Desktop development with C++** workload installed
- **Platform Toolset: v143 (Visual Studio 2022 C++ toolset)**
- Windows 10/11 SDK

---

## 📦 Dependencies

The project uses GLFW, GLAD, GLM, and stb_image.

The repository includes the GLFW headers, GLAD loader, GLM headers, stb_image header, and a **64-bit Windows GLFW static library** under `Libraries/`. The Visual Studio solution is therefore configured for **x64 only**. The redundant `stb.cpp` implementation has been removed; `stb_image.cpp` is the single translation unit that defines `STB_IMAGE_IMPLEMENTATION`.

---

## ⚙️ Build on another Windows computer

1. Install Visual Studio 2022 or newer with the **Desktop development with C++** workload.
2. Ensure the **MSVC v143 build tools** and a Windows 10/11 SDK are installed.
3. Clone this repository and open `OpenGL.sln`.
4. Select **x64** and **Debug** (or **Release**) in the Visual Studio toolbar.
5. Build using **Build → Build Solution**, then run the `Gravitation_OpenGL` target.

Do not select Win32/x86: the committed `Libraries/lib/glfw3.lib` contains x86-64 objects. If Visual Studio reports that v143 is missing, open Visual Studio Installer → Modify → Individual components and install the MSVC v143 build tools.

Run the executable with the repository root as its working directory because the shader files are loaded using relative paths (`default.vert` and `default.frag`).
