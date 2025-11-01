#version 330 core          // tell the compiler which GLSL version to use
layout (location = 0) in vec3 aPos; // declare an input attribute at location 0 (3D position)

uniform mat4 uMVP;

void main()
{
    gl_Position = uMVP * vec4(aPos.x, aPos.y, aPos.z, 1.0);   // pass the position through to clip space, 1.0 is w component
}