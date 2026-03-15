#ifndef GEOMETRY_UTILS_H
#define GEOMETRY_UTILS_H

#include <vector>

std::vector<float> createCircle(float radius, int segments);
std::vector<float> createSpokes(int numSpokes, float length);
unsigned int setupVAO(const std::vector<float>& vertices, unsigned int& vbo);

#endif
