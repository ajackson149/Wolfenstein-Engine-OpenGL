#pragma once
#include <glad/glad.h>
class Shader;

class Renderer {
public:
    explicit Renderer(Shader& shaderRef); // ctor takes a Shader& (matches main.cpp)
    ~Renderer();
    void draw();                           // draw with no arguments (matches main.cpp)
private:
    GLuint VAO = 0;
    GLuint VBO = 0;
	GLuint EBO = 0;
    Shader& shader;                        // stored reference to use inside draw()
};
