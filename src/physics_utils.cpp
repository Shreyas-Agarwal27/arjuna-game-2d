#include "physics_utils.h"
#include "game_constants.h"
#include "game_state.h"

#include <algorithm>

bool point_in_triangle(const glm::vec2& p, const glm::vec2& a, const glm::vec2& b, const glm::vec2& c) {
    auto cross2 = [](const glm::vec2& u, const glm::vec2& v) {
        return u.x * v.y - u.y * v.x;
    };

    glm::vec2 ab = b - a;
    glm::vec2 bc = c - b;
    glm::vec2 ca = a - c;

    float c1 = cross2(ab, p - a);
    float c2 = cross2(bc, p - b);
    float c3 = cross2(ca, p - c);

    const bool hasNeg = (c1 < 0.0f) || (c2 < 0.0f) || (c3 < 0.0f);
    const bool hasPos = (c1 > 0.0f) || (c2 > 0.0f) || (c3 > 0.0f);
    return !(hasNeg && hasPos);
}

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
    // convert to bird-local coordinates so shape checks match render geometry
    glm::vec2 local = ballPos - birdPos;

    const float bellyRadius = BIRD_BASE_RADIUS * BIRD_BELLY_SCALE;
    if (glm::length(local) <= bellyRadius + HIT_RADIUS) return true;

    const glm::vec2 faceCenter(0.0f, BIRD_FACE_OFFSET_Y);
    const float faceRadius = BIRD_BASE_RADIUS * BIRD_FACE_SCALE;
    if (glm::length(local - faceCenter) <= faceRadius + HIT_RADIUS) return true;

    const glm::vec2 beakA(BIRD_BEAK_X_INNER, BIRD_BEAK_Y_TOP);
    const glm::vec2 beakB(BIRD_BEAK_X_OUTER, BIRD_BEAK_Y_MID);
    const glm::vec2 beakC(BIRD_BEAK_X_INNER, BIRD_BEAK_Y_BOTTOM);
    if (point_in_triangle(local, beakA, beakB, beakC)) return true;

    if (point_segment_distance(local, beakA, beakB) <= HIT_RADIUS) return true;
    if (point_segment_distance(local, beakB, beakC) <= HIT_RADIUS) return true;
    if (point_segment_distance(local, beakC, beakA) <= HIT_RADIUS) return true;

    const glm::vec2 lf0(BIRD_LEFT_FOOT_X0, BIRD_LEFT_FOOT_Y0);
    const glm::vec2 lf1(BIRD_LEFT_FOOT_X1, BIRD_LEFT_FOOT_Y1);
    const glm::vec2 rf0(BIRD_RIGHT_FOOT_X0, BIRD_RIGHT_FOOT_Y0);
    const glm::vec2 rf1(BIRD_RIGHT_FOOT_X1, BIRD_RIGHT_FOOT_Y1);
    const float footThickness = 0.04f;
    if (point_segment_distance(local, lf0, lf1) <= HIT_RADIUS + footThickness) return true;
    if (point_segment_distance(local, rf0, rf1) <= HIT_RADIUS + footThickness) return true;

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