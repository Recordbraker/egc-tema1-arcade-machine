#include "object2D.h"

#include <vector>

#include "core/engine.h"
#include "utils/gl_utils.h"


Mesh* object2D1 ::CreateSquare(
    const std::string &name,
    glm::vec3 leftBottomCorner,
    float length,
    glm::vec3 color,
    bool fill)
{
    glm::vec3 corner = leftBottomCorner;

    std::vector<VertexFormat> vertices =
    {
        VertexFormat(corner, color),
        VertexFormat(corner + glm::vec3(length, 0, 0), color),
        VertexFormat(corner + glm::vec3(length, length, 0), color),
        VertexFormat(corner + glm::vec3(0, length, 0), color)
    };

    Mesh* square = new Mesh(name);
    std::vector<unsigned int> indices = { 0, 1, 2, 3 };

    if (!fill) {
        square->SetDrawMode(GL_LINE_LOOP);
    } else {
        indices.push_back(0);
        indices.push_back(2);
    }

    square->InitFromData(vertices, indices);
    return square;
}

Mesh* object2D1 ::CreateStartButton(
    const std::string &name,
    glm::vec3 leftBottomCorner,
    float length,
    glm::vec3 color,
    bool fill)
{
    glm::vec3 corner = leftBottomCorner;

    std::vector<VertexFormat> vertices =
    {
        VertexFormat(corner, color),
        VertexFormat(corner + glm::vec3(length, 0, 0), color),
        VertexFormat(corner + glm::vec3(length / 2, length / 2, 0), color),
        VertexFormat(corner + glm::vec3(length, length, 0), color),
        VertexFormat(corner + glm::vec3(0, length, 0), color)
    };

    Mesh* square = new Mesh(name);
    std::vector<unsigned int> indices = {0, 1, 2, 3, 4, 0 };

    if (!fill) {
        square->SetDrawMode(GL_LINE_LOOP);
    } else {
        indices.push_back(0);
        indices.push_back(2);
    }

    square->InitFromData(vertices, indices);
    return square;
}
Mesh* object2D1 ::CreateEngine(
    const std::string &name,
    glm::vec3 leftBottomCorner,
    float length,
    bool fill)
{
    glm::vec3 corner = leftBottomCorner;
    glm::vec3 color = glm::vec3(1, 0, 0);

    std::vector<VertexFormat> vertices =
    {
        VertexFormat(corner, color),
        VertexFormat(corner + glm::vec3(length / 16, 0, 0), color),
        VertexFormat(corner + glm::vec3(length / 16,  -length * (7.0f / 8), 0), color),
        VertexFormat(corner + glm::vec3(length * 4.0f / 16,  -length * (4.0f / 8), 0), color),
        VertexFormat(corner + glm::vec3(length * 4.5f / 16,  -length * (7.0f / 8), 0), color),
        VertexFormat(corner + glm::vec3(length * 7.0f / 16,  -length * (3.0f / 8), 0), color),
        VertexFormat(corner + glm::vec3(length * 9.0f / 16,  -length * (7.0f / 8), 0), color),
        VertexFormat(corner + glm::vec3(length * 12.0f / 16,  -length * (3.5f / 8), 0), color),
        VertexFormat(corner + glm::vec3(length * 15.0f / 16, -length * (7.0f / 8), 0), color),
        VertexFormat(corner + glm::vec3(length * 15.0f / 16, 0, 0), color),
        VertexFormat(corner + glm::vec3(length, 0, 0), color),
        VertexFormat(corner + glm::vec3(length, length, 0), color),
        VertexFormat(corner + glm::vec3(0, length, 0), color)
    };

    Mesh* square = new Mesh(name);
    std::vector<unsigned int> indices = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 0 };

    if (!fill) {
        square->SetDrawMode(GL_LINE_LOOP);
    } else {
        square->SetDrawMode(GL_TRIANGLE_FAN);
    }

    square->InitFromData(vertices, indices);
    return square;
}

Mesh* object2D1 ::CreateBrick(
    const std::string &name,
    glm::vec3 leftBottomCorner,
    float length,
    float width,
    glm::vec3 color,
    bool fill)
{
    glm::vec3 corner = leftBottomCorner;

    std::vector<VertexFormat> vertices =
    {
        VertexFormat(corner, color),
        VertexFormat(corner + glm::vec3(length, 0, 0), color),
        VertexFormat(corner + glm::vec3(length, width, 0), color),
        VertexFormat(corner + glm::vec3(0, width, 0), color)
    };

    Mesh* square = new Mesh(name);
    std::vector<unsigned int> indices = { 0, 1, 2, 3 };

    if (!fill) {
        square->SetDrawMode(GL_LINE_LOOP);
    } else {
        indices.push_back(0);
        indices.push_back(2);
    }

    square->InitFromData(vertices, indices);
    return square;
}

Mesh* object2D1::CreateBall(
    const std::string& name,
    glm::vec3 center,
    float radius,
    glm::vec3 color,
    bool fill)
{
    std::vector<VertexFormat> vertices;
    std::vector<unsigned int> indices;

    int numSegments = 50;
    float angleStep = 2 * M_PI / numSegments;

    vertices.push_back(VertexFormat(center, color));

    for (int i = 0; i <= numSegments; i++) {
        float angle = i * angleStep;
        float x = center.x + radius * cos(angle);
        float y = center.y + radius * sin(angle);
        vertices.push_back(VertexFormat(glm::vec3(x, y, 0), color));
    }

    for (int i = 1; i <= numSegments; i++) {
        indices.push_back(0);
        indices.push_back(i);
        indices.push_back(i + 1);
    }

    Mesh* ball = new Mesh(name);
    ball->InitFromData(vertices, indices);
    if (!fill)
        ball->SetDrawMode(GL_LINE_LOOP);

    return ball;
}
