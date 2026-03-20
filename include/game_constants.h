#ifndef GAME_CONSTANTS_H
#define GAME_CONSTANTS_H

// world and object sizes
const float WORLD_SIZE = 16.0f;
const float CANNON_HEIGHT = 2.0f;
const float SPOKE_LENGTH = 0.5f;

// physics
const float HIT_RADIUS = 0.1f;
const float BALL_VEL_Y = 2.0f;

// bird geometry (local to bird center)
const float BIRD_BASE_RADIUS = 0.4f;
const float BIRD_BELLY_SCALE = 0.85f;
const float BIRD_FACE_SCALE = 0.62f;
const float BIRD_FACE_OFFSET_Y = 0.38f;

const float BIRD_BEAK_X_INNER = 0.22f;
const float BIRD_BEAK_X_OUTER = 0.42f;
const float BIRD_BEAK_Y_TOP = 0.42f;
const float BIRD_BEAK_Y_MID = 0.38f;
const float BIRD_BEAK_Y_BOTTOM = 0.32f;

const float BIRD_LEFT_FOOT_X0 = -0.12f;
const float BIRD_LEFT_FOOT_Y0 = -0.28f;
const float BIRD_LEFT_FOOT_X1 = -0.18f;
const float BIRD_LEFT_FOOT_Y1 = -0.52f;

const float BIRD_RIGHT_FOOT_X0 = 0.12f;
const float BIRD_RIGHT_FOOT_Y0 = -0.28f;
const float BIRD_RIGHT_FOOT_X1 = 0.18f;
const float BIRD_RIGHT_FOOT_Y1 = -0.52f;

// game rules
const int ROUND_TIME = 15;
const int TOTAL_ROUNDS = 10;
const int SCORE_HIT_BIRD = 10;
const int SCORE_HIT_WHEEL = -1;

#endif