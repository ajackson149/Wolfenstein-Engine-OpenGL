#version 330 core          // fragment shader GLSL version
out vec4 FragColor;        // declare a single color output for the pixel

void main()
{
    FragColor = vec4(1.0f, 0.5f, 0.2f, 1.0f); // set a fixed RGBA color (orange)
}