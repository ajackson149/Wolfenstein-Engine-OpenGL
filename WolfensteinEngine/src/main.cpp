#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "shader.h"
#include "renderer.h"
#include "camera.h"

static GLFWwindow* g_Window = nullptr;
static Shader* g_Shader = nullptr;
static Renderer* g_Renderer = nullptr;
static Camera g_Camera;

const int WINDOW_WIDTH = 1920;
const int WINDOW_HEIGHT = 1080;

const float VERTICAL_FOV = 60.0f;
const float ZNEAR = 0.1f;
const float ZFAR = 100.0f;

float deltaTime = 0.0f;
float lastFrame = 0.0f;

float lastX = WINDOW_WIDTH / 2.0f;
float lastY = WINDOW_HEIGHT / 2.0f;
bool firstMouse = true;

// callback to update the GL viewport when the window is resized
static void framebuffer_size_callback(GLFWwindow*, int w, int h) {
    // adjust viewport to new framebuffer size
    glViewport(0, 0, w, h);
}

// press 1, 2 to swap view modes
static void processInput(GLFWwindow* window) {
    // Close window
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);

    // Camera movement
    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
        g_Camera.processKeyboard(GLFW_KEY_W, deltaTime);
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
        g_Camera.processKeyboard(GLFW_KEY_S, deltaTime);
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
        g_Camera.processKeyboard(GLFW_KEY_A, deltaTime);
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
        g_Camera.processKeyboard(GLFW_KEY_D, deltaTime);
    if (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS)
        g_Camera.processKeyboard(GLFW_KEY_SPACE, deltaTime);
    if (glfwGetKey(window, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS)
        g_Camera.processKeyboard(GLFW_KEY_LEFT_SHIFT, deltaTime);

    // Wireframe / Fill toggle
    if (glfwGetKey(window, GLFW_KEY_1) == GLFW_PRESS) {
        glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);  // normal filled rendering
    }
    if (glfwGetKey(window, GLFW_KEY_2) == GLFW_PRESS) {
        glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);  // wireframe mode
    }
}

void mouse_callback(GLFWwindow* window, double xpos, double ypos) {
    if (firstMouse) {
        lastX = xpos;
        lastY = ypos;
        firstMouse = false;
    }

    float xoffset = xpos - lastX;
    float yoffset = lastY - ypos; // reversed since y-coordinates go bottom to top
    lastX = xpos;
    lastY = ypos;

    g_Camera.processMouseMovement(xoffset, yoffset);
}

void scroll_callback(GLFWwindow* window, double xoffset, double yoffset) {
    g_Camera.processMouseScroll((float)yoffset);
}

static bool Init() {
    // initialize GLFW library
    if (!glfwInit()) {
        std::cerr << "Failed to initialize GLFW\n";
        return false;
    }

    // context hints
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    // create window
    g_Window = glfwCreateWindow(WINDOW_WIDTH, WINDOW_HEIGHT, "Wolfenstein Engine", nullptr, nullptr);
    if (!g_Window) {
        std::cerr << "Failed to create window\n";
        glfwTerminate();
        return false;
    }

    // set context to the window (context = the screen in which the calls will be executed on)
    glfwMakeContextCurrent(g_Window);
    // trigger that fires everytime the window is resized
    glfwSetFramebufferSizeCallback(g_Window, framebuffer_size_callback);
    glfwSetCursorPosCallback(g_Window, mouse_callback);
    glfwSetScrollCallback(g_Window, scroll_callback);
    glfwSetInputMode(g_Window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

    // loads function pointers with addresses from graphics driver (initially all nullptr)
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cerr << "Failed to initialize GLAD\n";
        return false;
    }

    std::cout << "OpenGL version: " << glGetString(GL_VERSION) << "\n";
    std::cout << "Renderer: " << glGetString(GL_RENDERER) << "\n";

    glEnable(GL_DEPTH_TEST); // ensure near objects obscure far ones (use later for hidden surface removal)

	// load shaders and create renderer
    g_Shader = new Shader("shaders/basic.vert", "shaders/basic.frag");
    g_Renderer = new Renderer(*g_Shader);

    return true;
}

int main() {
    // init
    if (!Init()) {
        return -1;
    }

    // update
    while (!glfwWindowShouldClose(g_Window)) {
        //time tracking
        float currentFrame = (float)glfwGetTime();
        deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;

        processInput(g_Window);
        // sets background color (R, G, B, Alpha (Opacity))
		glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
		// clear old pixels in the framebuffer (otherwise they will persist)
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        float aspect = (float)WINDOW_WIDTH / (float)WINDOW_HEIGHT;

        // Projection: perspective view
        glm::mat4 proj = glm::perspective(glm::radians(VERTICAL_FOV), aspect, ZNEAR, ZFAR);

        // View
        glm::mat4 view = g_Camera.getViewMatrix();

        // Model: rotate over time
        float t = (float)glfwGetTime();
        //float t = 0;
        glm::mat4 model = glm::rotate(glm::mat4(1.0f), t * glm::radians(45.0f), glm::vec3(1.0f, 1.0f, 0.0f));

        glm::mat4 mvp = proj * view * model;

        // Upload the matrix to shader
        g_Shader->use();
        g_Shader->setMat4("uMVP", glm::value_ptr(mvp));

        // draw to back buffer
        g_Renderer->draw();

		// swaps front and back buffers (back buffer becomes front buffer and is displayed)
        glfwSwapBuffers(g_Window);
		// process window events (keyboard, mouse, etc.)
        glfwPollEvents();
    }

	// cleanup, delete calls the destructor
    delete g_Renderer;
    delete g_Shader;
    glfwTerminate();
    return 0;
}
