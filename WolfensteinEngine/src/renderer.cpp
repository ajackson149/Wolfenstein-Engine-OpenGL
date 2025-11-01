#include "renderer.h"
#include "shader.h"

Renderer::Renderer(Shader& shaderRef) : shader(shaderRef) {
	// vertices for a rectangle (two triangles)
    float vertices[] = {
        -0.5f, -0.5f, -0.5f,  // back-bottom-left
         0.5f, -0.5f, -0.5f,  // back-bottom-right
         0.5f,  0.5f, -0.5f,  // back-top-right
        -0.5f,  0.5f, -0.5f,  // back-top-left
        -0.5f, -0.5f,  0.5f,  // front-bottom-left
         0.5f, -0.5f,  0.5f,  // front-bottom-right
         0.5f,  0.5f,  0.5f,  // front-top-right
        -0.5f,  0.5f,  0.5f   // front-top-left
    };

    unsigned int indices[] = {
        0, 1, 2, 2, 3, 0,  // back face
        4, 6, 5, 6, 4, 7,  // front face
        0, 3, 7, 7, 4, 0,  // left
        1, 5, 6, 6, 2, 1,  // right
        0, 4, 5, 5, 1, 0,  // bottom
        3, 2, 6, 6, 7, 3   // top
    };

	// generate VAO, VBO, and EBO id's
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &EBO);

	//bind VAO first, then bind and set VBO and EBO(s), and then configure vertex attributes(s).
    glBindVertexArray(VAO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

    // position attribute at location 0 (matches your vertex shader)
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
}

Renderer::~Renderer() {
    if (VAO) glDeleteVertexArrays(1, &VAO);
    if (VBO) glDeleteBuffers(1, &VBO);
	if (EBO) glDeleteBuffers(1, &EBO);
}

void Renderer::draw() {
    shader.use();                 // use the program stored in the renderer
    glBindVertexArray(VAO);
    glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, 0);
    glBindVertexArray(0);
}
