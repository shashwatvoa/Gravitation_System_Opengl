#version 330 core

out vec4 FragColor;

in float hemisphereSide;

void main()
{
    if (hemisphereSide >= 0.0)
    {
        FragColor = vec4(0.0, 0.0, 0.8, 0.5); // Blue
    }
    else
    {
        FragColor = vec4(0.0, 0.0, 0.8, 0.5); // Blue
    }
}