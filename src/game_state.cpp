#include "game_state.h"
#include "game_constants.h"
#include <iostream>
#include <cstdlib>
#include <algorithm>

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
AppState gameState = AppState::MENU;
int currRound = 1;
float roundTimer = 0.0f;

bool birdHitState = false;
float flickerTimer = 0.0f;
int flickerCount = 0;
bool birdColorRed = false;

void fire_ball() {
    if (gameState != AppState::PLAYING)
        return;

    if (!ballActive && !birdHitState) {
        ballActive = true;
        ballX = cannonX;
        ballY = CANNON_HEIGHT;
    }
}

void start_next_round() {
    if (currRound > TOTAL_ROUNDS) {
        gameState = AppState::GAMEOVER;
        std::cout << "\nGAME OVER" << std::endl;
        std::cout << "Final Score: " << score << std::endl;
        return;
    }

    ballActive = false;
    roundTimer = 0.0f;

    birdHitState = false;
    flickerCount = 0;
    birdColorRed = false;

    // randomize X between 2.0 and 14.0 (keeping it mostly on screen)
    targetX = 2.0f + static_cast<float>(rand()) / (static_cast<float>(RAND_MAX / 12.0f));
    
    // randomize wheel Y between 8.0 and 11.0
    wheelY = 8.0f + static_cast<float>(rand()) / (static_cast<float>(RAND_MAX / 3.0f));
    
    // randomize bird Y between 12.0 and 15.0
    birdY = 12.0f + static_cast<float>(rand()) / (static_cast<float>(RAND_MAX / 3.0f));
    
    std::cout << "\nRound " << currRound << " Started!" << std::endl;
    currRound++;
}

void start_game() {
    gameState = AppState::PLAYING;
    cannonX = 8.0f;
    ballActive = false;
    ballX = 0.0f;
    ballY = 0.0f;
    wheelAngle = 0.0f;
    score = 0;
    currRound = 1;
    roundTimer = 0.0f;
    birdHitState = false;
    flickerTimer = 0.0f;
    flickerCount = 0;
    birdColorRed = false;
    start_next_round();
}

void return_to_menu() {
    gameState = AppState::MENU;
    cannonX = 8.0f;
    ballActive = false;
    ballX = 0.0f;
    ballY = 0.0f;
    wheelAngle = 0.0f;
    score = 0;
    currRound = 1;
    roundTimer = 0.0f;
    birdHitState = false;
    flickerTimer = 0.0f;
    flickerCount = 0;
    birdColorRed = false;
}

int get_current_round_display() {
    return std::clamp(currRound - 1, 1, TOTAL_ROUNDS);
}