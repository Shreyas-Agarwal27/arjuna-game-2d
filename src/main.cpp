#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <iostream>
#include <vector>
#include <cmath>
#include <cstdlib>
#include <algorithm>

#include "game_constants.h"
#include "game_state.h"
#include "shader_utils.h"
#include "geometry_utils.h"
#include "physics_utils.h"
#include "ui_utils.h"

// window dimensions based on the 16x16 world aspect ratio
const unsigned int SCR_WIDTH = 1100; // 800 Game + 300 UI Panel
const unsigned int UI_WIDTH = 300;
const unsigned int SCR_HEIGHT = 800;

// global wheel vertex count for updating based on cheats
unsigned int g_wheelVertexCount = 0;

void key_callback(GLFWwindow* window, int key, int scancode, int action, int mods) {
    if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);
}

void mouse_button_callback(GLFWwindow* window, int button, int action, int mods) {
    if (UI::WantsMouseCapture())
        return;

    if (gameState != AppState::PLAYING) 
        return;

    if (button == GLFW_MOUSE_BUTTON_LEFT && action == GLFW_PRESS) {
        fire_ball();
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
    glfwSetKeyCallback(window, key_callback);
    glfwSetMouseButtonCallback(window, mouse_button_callback);

    unsigned int shaderProgram = compileShaders("shaders/vertex.glsl", "shaders/fragment.glsl");
    // cannon (triangle)
    std::vector<float> cannonVerts = {
        -0.5f, 0.0f,
        0.5f, 0.0f,
        0.0f, CANNON_HEIGHT
    };

    glViewport(0, 0, SCR_WIDTH-UI_WIDTH, SCR_HEIGHT);

    // bird base circle reused for belly + face via transforms
    std::vector<float> birdVerts = createCircle(BIRD_BASE_RADIUS, 16);

    // beak (triangle)
    std::vector<float> beakVerts = {
        BIRD_BEAK_X_INNER, BIRD_BEAK_Y_TOP,
        BIRD_BEAK_X_OUTER, BIRD_BEAK_Y_MID,
        BIRD_BEAK_X_INNER, BIRD_BEAK_Y_BOTTOM
    };

    // feet (2 lines)
    std::vector<float> feetVerts = {
        BIRD_LEFT_FOOT_X0, BIRD_LEFT_FOOT_Y0,  BIRD_LEFT_FOOT_X1, BIRD_LEFT_FOOT_Y1,
        BIRD_RIGHT_FOOT_X0, BIRD_RIGHT_FOOT_Y0, BIRD_RIGHT_FOOT_X1, BIRD_RIGHT_FOOT_Y1
    };
    
    // wheel spokes
    std::vector<float> wheelVerts = createSpokes(numSpokes, SPOKE_LENGTH);
    g_wheelVertexCount = wheelVerts.size() / 2;
    
    // ball (small circle)
    std::vector<float> ballVerts = createCircle(0.05f, 12);

    // Setup VAOs and VBOs
    unsigned int cannonVBO, birdVBO, beakVBO, feetVBO, wheelVBO, ballVBO;
    unsigned int cannonVAO = setupVAO(cannonVerts, cannonVBO);
    unsigned int birdVAO = setupVAO(birdVerts, birdVBO);
    unsigned int beakVAO = setupVAO(beakVerts, beakVBO);
    unsigned int feetVAO = setupVAO(feetVerts, feetVBO);
    unsigned int wheelVAO = setupVAO(wheelVerts, wheelVBO);
    unsigned int ballVAO = setupVAO(ballVerts, ballVBO);

    // matrix setup
    // orthographic projection matching the world size
    glm::mat4 projection = glm::ortho(0.0f, WORLD_SIZE, 0.0f, WORLD_SIZE, -1.0f, 1.0f);
    
    int transformLoc = glGetUniformLocation(shaderProgram, "transform");
    int projLoc = glGetUniformLocation(shaderProgram, "projection");
    int colorLoc = glGetUniformLocation(shaderProgram, "objectColor");

    UI::Init(window);
    
    // store wheel geometry for updating from cheat menu
    UI::SetWheelGeometry(wheelVAO, wheelVBO);
    UI::SetWheelVertexCountPtr(&g_wheelVertexCount);

    // game loop
    while (!glfwWindowShouldClose(window)) {

        float currentFrame = glfwGetTime();
        deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;
        // Start ImGui frame
        UI::NewFrame();
        // render
        glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);
        if (gameState == AppState::PLAYING) {
            const bool allow_game_keyboard = !UI::WantsKeyboardCapture();

            if (allow_game_keyboard && glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS) {
                cannonX -= cannonSpeed * deltaTime;
                if (cannonX < 0.5f) cannonX = 0.5f; // clamp left
            }
            if (allow_game_keyboard && glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS) {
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
                        start_next_round();
                    }
                }
            }
            else{
                roundTimer += deltaTime;
                if (roundTimer >= ROUND_TIME) {
                    std::cout << "Time's up! Moving to next round." << std::endl;
                    start_next_round();
                }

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
        }

        glUseProgram(shaderProgram);
        glUniformMatrix4fv(projLoc, 1, GL_FALSE, glm::value_ptr(projection));

        // update wheel geometry if spokes changed
        UI::UpdateWheelGeometry();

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
        glDrawArrays(GL_LINES, 0, g_wheelVertexCount);

        // render bird
        glm::mat4 birdModel = glm::translate(glm::mat4(1.0f), glm::vec3(targetX, birdY, 0.0f));
        float bodyR = 1.0f, bodyG = 0.8f, bodyB = 0.0f;
        if (birdHitState && birdColorRed) {
            bodyR = 1.0f;
            bodyG = 0.0f;
            bodyB = 0.0f;
        }

        // feet
        glUniformMatrix4fv(transformLoc, 1, GL_FALSE, glm::value_ptr(birdModel));
        glUniform3f(colorLoc, 0.85f, 0.45f, 0.10f);
        glBindVertexArray(feetVAO);
        glDrawArrays(GL_LINES, 0, feetVerts.size() / 2);

        // belly circle
        model = glm::scale(birdModel, glm::vec3(BIRD_BELLY_SCALE, BIRD_BELLY_SCALE, 1.0f));
        glUniformMatrix4fv(transformLoc, 1, GL_FALSE, glm::value_ptr(model));
        glUniform3f(colorLoc, bodyR, bodyG, bodyB);
        glBindVertexArray(birdVAO);
        glDrawArrays(GL_TRIANGLE_FAN, 0, birdVerts.size() / 2);

        // face circle
        model = glm::translate(birdModel, glm::vec3(0.0f, BIRD_FACE_OFFSET_Y, 0.0f));
        model = glm::scale(model, glm::vec3(BIRD_FACE_SCALE, BIRD_FACE_SCALE, 1.0f));
        glUniformMatrix4fv(transformLoc, 1, GL_FALSE, glm::value_ptr(model));
        glUniform3f(colorLoc, bodyR, bodyG, bodyB);
        glBindVertexArray(birdVAO);
        glDrawArrays(GL_TRIANGLE_FAN, 0, birdVerts.size() / 2);

        // eye

        model = glm::translate(birdModel, glm::vec3(0.09f, 0.43f, 0.0f));
        model = glm::scale(model, glm::vec3(0.70f, 0.70f, 1.0f));
        glUniformMatrix4fv(transformLoc, 1, GL_FALSE, glm::value_ptr(model));
        glUniform3f(colorLoc, 0.0f, 0.0f, 0.0f);
        glBindVertexArray(ballVAO);
        glDrawArrays(GL_TRIANGLE_FAN, 0, ballVerts.size() / 2);

        // beak triangle
        glUniformMatrix4fv(transformLoc, 1, GL_FALSE, glm::value_ptr(birdModel));
        glUniform3f(colorLoc, 1.0f, 0.45f, 0.0f);
        glBindVertexArray(beakVAO);
        glDrawArrays(GL_TRIANGLES, 0, 3);

        // render ball (if active)
        if (ballActive) {
            model = glm::translate(glm::mat4(1.0f), glm::vec3(ballX, ballY, 0.0f));
            glUniformMatrix4fv(transformLoc, 1, GL_FALSE, glm::value_ptr(model));
            glUniform3f(colorLoc, 1.0f, 0.0f, 0.0f); // red
            glBindVertexArray(ballVAO);
            glDrawArrays(GL_TRIANGLE_FAN, 0, ballVerts.size() / 2);
        }

        UI::RenderDashboard();
        UI::RenderStartEndScreens();
        // draw ImGui over the top of the game
        UI::RenderDrawData();

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    UI::Cleanup();
    glfwTerminate();
    return 0;
}