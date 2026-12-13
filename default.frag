#version 330 core

out vec4 FragColor;

in vec3 Normal;
in vec2 TexCoord;

void main()
{
    vec3 color = vec3(0.2, 0.5, 1.0);

    FragColor = vec4(color, 1.0);
}