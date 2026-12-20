# Build and Run

## Requirements
The inspected project targets Windows 10/11, Visual Studio 2022 or newer, Desktop development with C++, MSVC v143, Windows SDK, and x64. The Visual Studio project has Debug|x64 and Release|x64 configurations. The committed GLFW library is 64-bit; do not select Win32/x86.

## Build
1. Clone the repository and open `OpenGL.sln`.
2. Select **x64** and **Debug** or **Release**.
3. Ensure v143 build tools and a Windows 10/11 SDK are installed.
4. Select **Build → Build Solution**.
5. Run the `Gravitation_OpenGL` target.

## Assets and working directory
The shader class reads `default.vert` and `default.frag` using relative paths. Run with the repository root as working directory, or change asset loading to use a known asset path.

## Dependencies
Headers are under `Libraries/include`; the GLFW static library is under `Libraries/lib`. The project links `glfw3.lib` and `opengl32.lib`. GLAD, GLM, and stb_image are present in the repository.

## Troubleshooting
- **Missing v143:** install the MSVC v143 build tools through Visual Studio Installer.
- **GLFW linker error:** confirm x64 configuration and `Libraries/lib/glfw3.lib`.
- **Shader file read error:** verify process working directory and both shader files.
- **Black/incorrect render:** inspect GLAD initialisation, shader compile/link logs, vertex attribute layout, and framebuffer size.

The inspected repository documents a Visual Studio build; CMake support should not be assumed.
