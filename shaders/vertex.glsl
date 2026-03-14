#version 330 core
layout (location = 0) in vec2 aPos;

uniform mat4 transform; // handles position, rotation, and scaling
uniform mat4 projection; // maps the 16x16 world to the viewport

void main()
{
    gl_Position = projection * transform * vec4(aPos, 0.0, 1.0);
}