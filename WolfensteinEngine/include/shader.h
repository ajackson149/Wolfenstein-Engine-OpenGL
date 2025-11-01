#pragma once                         // ensure the header is included only once per translation unit
#include <string>                    // needed for std::string
#include <glad/glad.h>               // OpenGL function declarations (loaded by GLAD at runtime)

class Shader {
    public:
        // constructor takes paths to vertex & fragment shader files
        Shader(const char* vertexPath, const char* fragmentPath); // compiles + links shaders into a program
        ~Shader();                         // destructor releases the GL program
        void use() const;                  // bind (activate) the shader program for subsequent draw calls
        GLuint id() const { return program_; } // accessor to the raw GL program id (useful later)
        void setMat4(const char* name, const float* value) const; //Upload 4x4 Matrix to GPU

    private:
        GLuint program_ = 0;               // the OpenGL program handle

        static std::string loadFile(const char* path);    // helper to read a whole text file into a string
        static GLuint compile(GLenum type, const char* src); // helper to compile a shader of a given stage
};
