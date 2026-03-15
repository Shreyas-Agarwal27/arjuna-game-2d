#include "physics_utils.h"
#include "game_constants.h"
#include "game_state.h"

#include <algorithm>

float point_segment_distance(glm::vec2 p, glm::vec2 a, glm::vec2 b) {
    glm::vec2 ba = b - a;
    float len_sq = glm::dot(ba, ba);

    if (len_sq == 0.0f) {
        return glm::distance(p, a);
    }

    float t = std::max(0.0f, std::min(1.0f, glm::dot(p - a, ba) / len_sq));
    glm::vec2 projection = a + t * ba;

    return glm::distance(p, projection);
}

bool check_bird_collision(glm::vec2 ballPos, glm::vec2 birdPos){
    // distance between 2 circles
    if (glm::length(ballPos - birdPos) <= (0.4f + HIT_RADIUS)) return true;
    return false;
}

bool check_wheel_collision(glm::vec2 ballPos, glm::vec2 wheelPos){
    bool hitWheel = false;
            
    // wheel center collision
    if (glm::distance(ballPos, wheelPos) <= HIT_RADIUS) {
        hitWheel = true;
    }
    
    // spoke collisions
    for(int i = 0; i < numSpokes; ++i) {
        float angle = wheelAngle + i * (2.0f * M_PI / (float) numSpokes);
        glm::vec2 spokeEnd = wheelPos + glm::vec2(cos(angle), sin(angle)) * SPOKE_LENGTH;
        
        if (point_segment_distance(ballPos, wheelPos, spokeEnd) <= HIT_RADIUS) {
            hitWheel = true;
            break;
        }
    }
    return hitWheel;
}