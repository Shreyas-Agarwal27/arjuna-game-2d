#ifndef PHYSICS_UTILS_H
#define PHYSICS_UTILS_H

#include <glm/glm.hpp>

float point_segment_distance(glm::vec2 p, glm::vec2 a, glm::vec2 b);
bool check_bird_collision(glm::vec2 ballPos, glm::vec2 birdPos);
bool check_wheel_collision(glm::vec2 ballPos, glm::vec2 wheelPos);


#endif
