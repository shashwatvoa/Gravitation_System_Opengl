#version 330 core

out vec4 FragColor;

in float hemisphereSide;

void main()
{
    if (hemisphereSide >= 0.0)
    {
        FragColor = vec4(1.0, 0.0, 0.0, 1.0); // Red
    }
    else
    {
        FragColor = vec4(0.0, 0.0, 1.0, 1.0); // Blue
    }
}