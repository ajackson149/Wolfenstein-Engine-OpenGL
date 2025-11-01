#include "shader.h"                   // include our own header so definitions match declarations
#include <fstream>                    // file reading
#include <sstream>                    // string streams to collect file contents
#include <iostream>                   // for error logging to std::cerr

// read the entire file at 'path' into a std::string
std::string Shader::loadFile(const char* path) {
    std::ifstream f(path);            // open the file
    std::stringstream ss;             // make a string stream to accumulate bytes
    ss << f.rdbuf();                  // read the entire file buffer into the stream
    return ss.str();                  // return the resulting string
}

// compile a shader stage (vertex/fragment) from source text 'src'
GLuint Shader::compile(GLenum type, const char* src) {
    GLuint s = glCreateShader(type);  // create an empty shader object for the given stage
    glShaderSource(s, 1, &src, nullptr); // upload source code into the shader object
    glCompileShader(s);               // trigger compilation
    
    GLint success = 0;                     // variable to hold compilation status
    glGetShaderiv(s, GL_COMPILE_STATUS, &success); // query compile status
    if (!success) {                        // if compilation failed
        char log[1024];               // buffer for the error log
        glGetShaderInfoLog(s, sizeof log, nullptr, log); // fetch the log
        std::cerr << "Shader compile error: " << log << "\n"; // print the error
    }

    return s;                         // return the created shader object (compiled or not)
}

// constructor: load files, compile both stages, link into a program
Shader::Shader(const char* vertexPath, const char* fragmentPath) {
    std::string vsrc = loadFile(vertexPath);      // read vertex shader file into string
    std::string fsrc = loadFile(fragmentPath);    // read fragment shader file into string

    std::cout << "Loaded vertex shader: " << vertexPath << " (" << vsrc.size() << " bytes)\n";
    std::cout << "Loaded fragment shader: " << fragmentPath << " (" << fsrc.size() << " bytes)\n";

    GLuint vertexShader = compile(GL_VERTEX_SHADER, vsrc.c_str()); // compile vertex shader
    GLuint fragmentShader = compile(GL_FRAGMENT_SHADER, fsrc.c_str()); // compile fragment shader

    program_ = glCreateProgram();                 // create an empty program object
    glAttachShader(program_, vertexShader);                 // attach vertex shader to the program
    glAttachShader(program_, fragmentShader);                 // attach fragment shader to the program
    glLinkProgram(program_);                      // link both stages into a complete GPU program

    GLint success = 0;                                 // linking status
    glGetProgramiv(program_, GL_LINK_STATUS, &success);// query link success
    if (!success) {                                    // if linking failed
        char log[1024];                           // buffer for link log
        glGetProgramInfoLog(program_, sizeof log, nullptr, log); // fetch log
        std::cerr << "Program link error: " << log << "\n";      // print error
    }

    glDeleteShader(vertexShader);                           // shaders no longer needed after linking
    glDeleteShader(fragmentShader);                           // delete fragment shader object
}

// destructor: free the GPU program when the object dies
Shader::~Shader() {
    if (program_) {
        glDeleteProgram(program_);               // delete program if it exists
    }
}

// bind the program so subsequent GL calls use it
void Shader::use() const {
    glUseProgram(program_);                       // set as current shader program
}

void Shader::setMat4(const char* name, const float* value) const {
    GLint loc = glGetUniformLocation(program_, name);
    if (loc == -1) {
        std::cerr << "Warning: uniform '" << name << "' not found in shader program.\n";
    }
    glUniformMatrix4fv(loc, 1, GL_FALSE, value);
}
