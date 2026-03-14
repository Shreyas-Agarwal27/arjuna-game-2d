#version 330 core
out vec4 FragColor;

uniform vec3 objectColor; // to color the bird, wheel and cannon differently

void main()
{
    FragColor = vec4(objectColor, 1.0f);
}