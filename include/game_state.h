#ifndef GAME_STATE_H
#define GAME_STATE_H

enum class AppState {MENU, PLAYING, GAMEOVER};
extern AppState gameState;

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

void fire_ball();
void start_next_round();
void start_game();
void return_to_menu();
int get_current_round_display();

#endif
