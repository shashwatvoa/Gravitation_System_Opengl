#version 330 core

out vec4 FragColor;
in float hemisphereSide;

uniform vec3 sphereColor;

void main()
{
    float sideShade = hemisphereSide >= 0.0 ? 1.0 : 0.78;
    FragColor = vec4(sphereColor * sideShade, 1.0);
}
