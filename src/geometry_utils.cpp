#include "geometry_utils.h"

#include <glad/glad.h>

#include <cmath>
#include <vector>

std::vector<float> createCircle(float radius, int segments) {
    std::vector<float> vertices;
    vertices.push_back(0.0f);
    vertices.push_back(0.0f);
    for (int i = 0; i <= segments; ++i) {
        float angle = i * 2.0f * M_PI / segments;
        vertices.push_back(cos(angle) * radius);
        vertices.push_back(sin(angle) * radius);
    }
    return vertices;
}

std::vector<float> createSpokes(int numSpokes, float length) {
    std::vector<float> vertices;
    for (int i = 0; i < numSpokes; ++i) {
        float angle = i * 2.0f * M_PI / numSpokes;
        vertices.push_back(0.0f);
        vertices.push_back(0.0f);
        vertices.push_back(cos(angle) * length);
        vertices.push_back(sin(angle) * length);
    }
    return vertices;
}

unsigned int setupVAO(const std::vector<float>& vertices, unsigned int& vbo) {
    unsigned int vao;
    glGenVertexArrays(1, &vao);
    glGenBuffers(1, &vbo);
    glBindVertexArray(vao);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float), vertices.data(), GL_STATIC_DRAW);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    return vao;
}
