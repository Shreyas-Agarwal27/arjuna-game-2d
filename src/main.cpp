#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <iostream>
#include <vector>
#include <cmath>
#include <fstream>
#include <sstream>

#include "game_constants.h"

// window dimensions based on the 16x16 world aspect ratio
const unsigned int SCR_WIDTH = 800;
const unsigned int SCR_HEIGHT = 800;

float cannonX = 8.0f;

bool ballActive = false;      // true if a ball is on screen
float ballX = 0.0f;
float ballY = 0.0f;

float wheelAngle = 0.0f;      // current rotation angle of the wheel
float currentRPM = 30.0f;     // wheel rotating speed

float targetX = 8.0f;    // X coordinate for both wheel and bird
float wheelY = 10.0f;
float birdY = 14.0f;

float deltaTime = 0.0f;       // time between current frame and last frame
float lastFrame = 0.0f;       // time of last frame

unsigned int compileShaders(const char* vertexPath, const char* fragmentPath) {
    auto readCode = [](const char* path) {
        std::ifstream file(path);
        if(!file) throw std::runtime_error("Failed to open file");
        std::stringstream buffer;
        buffer << file.rdbuf();
        return buffer.str();
    };
    std::string vCodeStr = readCode(vertexPath);
    std::string fCodeStr = readCode(fragmentPath);
    const char* vCode = vCodeStr.c_str();
    const char* fCode = fCodeStr.c_str();

    unsigned int vertex, fragment, program;
    vertex = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertex, 1, &vCode, NULL);
    glCompileShader(vertex);

    fragment = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragment, 1, &fCode, NULL);
    glCompileShader(fragment);

    program = glCreateProgram();
    glAttachShader(program, vertex);
    glAttachShader(program, fragment);
    glLinkProgram(program);

    glDeleteShader(vertex);
    glDeleteShader(fragment);
    return program;
}

std::vector<float> createCircle(float radius, int segments) {
    std::vector<float> vertices;
    vertices.push_back(0.0f); vertices.push_back(0.0f); // center
    for(int i = 0; i <= segments; ++i) {
        float angle = i * 2.0f * M_PI / segments;
        vertices.push_back(cos(angle) * radius);
        vertices.push_back(sin(angle) * radius);
    }
    return vertices;
}

std::vector<float> createSpokes(int num_spokes, float length) {
    std::vector<float> vertices;
    for(int i = 0; i < num_spokes; ++i) {
        float angle = i * 2.0f * M_PI / num_spokes;
        vertices.push_back(0.0f); vertices.push_back(0.0f); // center
        vertices.push_back(cos(angle) * length);
        vertices.push_back(sin(angle) * length);
    }
    return vertices;
}

unsigned int setupVAO(const std::vector<float>& vertices, unsigned int& vbo) {
    unsigned int vao;
    glGenVertexArrays(1, &vao);
    glGenBuffers(1, &vbo);
    glBindVertexArray(vao);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float), vertices.data(), GL_STATIC_DRAW);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    return vao;
}

void key_callback(GLFWwindow* window, int key, int scancode, int action, int mods) {
    if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);

    if (key == GLFW_KEY_LEFT && (action == GLFW_PRESS || action == GLFW_REPEAT)) {
        cannonX -= 0.5f; 
        if (cannonX < 0.5f) 
            cannonX = 0.5f; // clamp to left wall
    }
    if (key == GLFW_KEY_RIGHT && (action == GLFW_PRESS || action == GLFW_REPEAT)) {
        cannonX += 0.5f;
        if (cannonX > WORLD_SIZE - 0.5f) 
            cannonX = WORLD_SIZE - 0.5f; // clamp to right wall
    }
}

void mouse_button_callback(GLFWwindow* window, int button, int action, int mods) {
    if (button == GLFW_MOUSE_BUTTON_LEFT && action == GLFW_PRESS) {
        if (!ballActive) { 
            // only shoot if a ball isn't already shot
            ballActive = true;
            ballX = cannonX;
            ballY = CANNON_HEIGHT; // start at the tip of the cannon
        }
    }
}

int main() {
    // glfw: initialize and configure
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    // glfw window creation
    GLFWwindow* window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "Draupadī-svayamvara", NULL, NULL);
    if (window == NULL) {
        std::cout << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);

    // glad: load all OpenGL function pointers
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cout << "Failed to initialize GLAD" << std::endl;
        return -1;
    }
    glfwMakeContextCurrent(window);
    glfwSetKeyCallback(window, key_callback);
    glfwSetMouseButtonCallback(window, mouse_button_callback);

    unsigned int shaderProgram = compileShaders("shaders/vertex.glsl", "shaders/fragment.glsl");
    // cannon (triangle)
    std::vector<float> cannonVerts = {
        -0.5f, 0.0f,
        0.5f, 0.0f,
        0.0f, CANNON_HEIGHT
    };

    glViewport(0, 0, SCR_WIDTH, SCR_HEIGHT);

    // bird (circle for now)
    std::vector<float> birdVerts = createCircle(0.4f, 16);
    
    // wheel spokes (4 spokes by default)
    std::vector<float> wheelVerts = createSpokes(4, SPOKE_LENGTH);
    
    // ball (small circle)
    std::vector<float> ballVerts = createCircle(0.05f, 12);

    // Setup VAOs and VBOs
    unsigned int cannonVBO, birdVBO, wheelVBO, ballVBO;
    unsigned int cannonVAO = setupVAO(cannonVerts, cannonVBO);
    unsigned int birdVAO = setupVAO(birdVerts, birdVBO);
    unsigned int wheelVAO = setupVAO(wheelVerts, wheelVBO);
    unsigned int ballVAO = setupVAO(ballVerts, ballVBO);

    // matrix setup
    // orthographic projection matching the world size
    glm::mat4 projection = glm::ortho(0.0f, WORLD_SIZE, 0.0f, WORLD_SIZE, -1.0f, 1.0f);
    
    int transformLoc = glGetUniformLocation(shaderProgram, "transform");
    int projLoc = glGetUniformLocation(shaderProgram, "projection");
    int colorLoc = glGetUniformLocation(shaderProgram, "objectColor");

    // game loop
    while (!glfwWindowShouldClose(window)) {

        float currentFrame = glfwGetTime();
        deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;

        // render
        glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        glUseProgram(shaderProgram);
        glUniformMatrix4fv(projLoc, 1, GL_FALSE, glm::value_ptr(projection));

        float radiansPerSec = (currentRPM / 60.0f) * (2.0f * M_PI);
        wheelAngle += radiansPerSec * deltaTime;

        if (ballActive) {
            ballY += BALL_VEL_Y * deltaTime; 
            
            // remove ball if it goes past the top of the world
            if (ballY > WORLD_SIZE) {
                ballActive = false;
            }
        }

        // render cannon
        glm::mat4 model = glm::translate(glm::mat4(1.0f), glm::vec3(cannonX, 0.0f, 0.0f));
        glUniformMatrix4fv(transformLoc, 1, GL_FALSE, glm::value_ptr(model));
        glUniform3f(colorLoc, 0.2f, 0.2f, 0.2f); // gray
        glBindVertexArray(cannonVAO);
        glDrawArrays(GL_TRIANGLES, 0, 3);

        // render wheel
        model = glm::translate(glm::mat4(1.0f), glm::vec3(targetX, wheelY, 0.0f));
        model = glm::rotate(model, wheelAngle, glm::vec3(0.0f, 0.0f, 1.0f));
        glUniformMatrix4fv(transformLoc, 1, GL_FALSE, glm::value_ptr(model));
        glUniform3f(colorLoc, 0.0f, 0.0f, 1.0f); // blue
        glBindVertexArray(wheelVAO);
        glDrawArrays(GL_LINES, 0, wheelVerts.size() / 2);

        // render bird
        model = glm::translate(glm::mat4(1.0f), glm::vec3(targetX, birdY, 0.0f));
        glUniformMatrix4fv(transformLoc, 1, GL_FALSE, glm::value_ptr(model));
        glUniform3f(colorLoc, 1.0f, 0.8f, 0.0f); // yellow
        glBindVertexArray(birdVAO);
        glDrawArrays(GL_TRIANGLE_FAN, 0, birdVerts.size() / 2);

        // render ball (if active)
        if (ballActive) {
            model = glm::translate(glm::mat4(1.0f), glm::vec3(ballX, ballY, 0.0f));
            glUniformMatrix4fv(transformLoc, 1, GL_FALSE, glm::value_ptr(model));
            glUniform3f(colorLoc, 1.0f, 0.0f, 0.0f); // red
            glBindVertexArray(ballVAO);
            glDrawArrays(GL_TRIANGLE_FAN, 0, ballVerts.size() / 2);
        }

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwTerminate();
    return 0;
}