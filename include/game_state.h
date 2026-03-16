#ifndef GAME_STATE_H
#define GAME_STATE_H

extern float cannonX;
extern float cannonSpeed;

extern bool ballActive;
extern float ballX;
extern float ballY;

extern float wheelAngle;
extern float currentRPM;
extern int numSpokes;

extern float targetX;
extern float wheelY;
extern float birdY;

extern float deltaTime;
extern float lastFrame;

extern int score;
extern int currRound;
extern float roundTimer;

extern bool birdHitState;
extern float flickerTimer;
extern int flickerCount;
extern bool birdColorRed;

#endif
