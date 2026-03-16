#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <iostream>
#include <vector>
#include <cmath>
#include <cstdlib>

#include "game_constants.h"
#include "game_state.h"
#include "shader_utils.h"
#include "geometry_utils.h"
#include "physics_utils.h"

// window dimensions based on the 16x16 world aspect ratio
const unsigned int SCR_WIDTH = 800;
const unsigned int SCR_HEIGHT = 800;

float cannonX = 8.0f;
float cannonSpeed = 4.0f;

bool ballActive = false;      // true if a ball is on screen
float ballX = 0.0f;
float ballY = 0.0f;

float wheelAngle = 0.0f;      // current rotation angle of the wheel
float currentRPM = 30.0f;     // wheel rotating speed
int numSpokes = 4;

float targetX = 8.0f;    // X coordinate for both wheel and bird
float wheelY = 10.0f;
float birdY = 14.0f;

float deltaTime = 0.0f;       // time between current frame and last frame
float lastFrame = 0.0f;       // time of last frame

int score = 0;
int currRound = 1;
float roundTimer = 0.0f;

bool birdHitState = false;
float flickerTimer = 0.0f;
int flickerCount = 0;
bool birdColorRed = false;

void start_next_round(GLFWwindow* window) {
    if (currRound > TOTAL_ROUNDS) {
        std::cout << "\nGAME OVER" << std::endl;
        std::cout << "Final Score: " << score << std::endl;
        glfwSetWindowShouldClose(window, true);
        return;
    }

    ballActive = false;
    roundTimer = 0.0f;

    birdHitState = false;
    flickerCount = 0;
    birdColorRed = false;

    // randomize X between 2.0 and 14.0 (keeping it mostly on screen)
    targetX = 2.0f + static_cast<float>(rand()) / (static_cast<float>(RAND_MAX / 12.0f));
    
    // randomize wheel Y between 8.0 and 12.0
    wheelY = 8.0f + static_cast<float>(rand()) / (static_cast<float>(RAND_MAX / 4.0f));
    
    // randomize bird Y between 12.0 and 16.0
    birdY = 12.0f + static_cast<float>(rand()) / (static_cast<float>(RAND_MAX / 4.0f));
    
    std::cout << "\nRound " << currRound << " Started!" << std::endl;
    currRound++;
}

void key_callback(GLFWwindow* window, int key, int scancode, int action, int mods) {
    if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);
}

void mouse_button_callback(GLFWwindow* window, int button, int action, int mods) {
    if (button == GLFW_MOUSE_BUTTON_LEFT && action == GLFW_PRESS) {
        if (!ballActive && !birdHitState) { 
            // only shoot if a ball isn't already shot and bird is not currently flickering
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
    
    // wheel spokes
    std::vector<float> wheelVerts = createSpokes(numSpokes, SPOKE_LENGTH);
    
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
    start_next_round(window);
    while (!glfwWindowShouldClose(window)) {

        float currentFrame = glfwGetTime();
        deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;

        if (glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS) {
            cannonX -= cannonSpeed * deltaTime;
            if (cannonX < 0.5f) cannonX = 0.5f; // clamp left
        }
        if (glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS) {
            cannonX += cannonSpeed * deltaTime;
            if (cannonX > WORLD_SIZE - 0.5f) cannonX = WORLD_SIZE - 0.5f; // clamp right
        }
        
        if (birdHitState) {
            // freeze timer and show flicker
            flickerTimer += deltaTime;
            if (flickerTimer >= 0.15f) {
                flickerTimer = 0.0f;
                birdColorRed = !birdColorRed;
                flickerCount++;

                // 6 toggles = 3 full cycles of (red -> yellow)
                if (flickerCount >= 6) { 
                    start_next_round(window);
                }
            }
        }
        else{
            roundTimer += deltaTime;
            if (roundTimer >= ROUND_TIME) {
                std::cout << "Time's up! Moving to next round." << std::endl;
                start_next_round(window);
            }

            // render
            glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
            glClear(GL_COLOR_BUFFER_BIT);

            glUseProgram(shaderProgram);
            glUniformMatrix4fv(projLoc, 1, GL_FALSE, glm::value_ptr(projection));

            float radiansPerSec = (currentRPM / 60.0f) * (2.0f * M_PI);
            wheelAngle += radiansPerSec * deltaTime;

            if (ballActive) {
                ballY += BALL_VEL_Y * deltaTime; 
                
                glm::vec2 ballPos(ballX, ballY);
                glm::vec2 wheelPos(targetX, wheelY);
                glm::vec2 birdPos(targetX, birdY);
                
                if (check_wheel_collision(ballPos, wheelPos)) {
                    score += SCORE_HIT_WHEEL;
                    std::cout << score << std::endl;
                    ballActive = false;
                } 
                else {
                    // bird collision
                    if(check_bird_collision(ballPos, birdPos)){
                        score += SCORE_HIT_BIRD;
                        std::cout << score << std::endl;
                        ballActive = false;
                        birdHitState = true;
                        flickerTimer = 0.0f;
                        flickerCount = 0;
                        birdColorRed = true;
                    }
                }

                // remove ball if it goes past the top of the world
                if (ballY > WORLD_SIZE) {
                    ballActive = false;
                }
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
        if (birdHitState && birdColorRed) {
            glUniform3f(colorLoc, 1.0f, 0.0f, 0.0f); // red
        }
        else {
            glUniform3f(colorLoc, 1.0f, 0.8f, 0.0f); // yellow
        }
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