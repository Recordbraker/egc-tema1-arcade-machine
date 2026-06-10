#pragma once

#include "Tema1.h"

#include "components/text_renderer.h"

struct Destroy {
    bool startToDestroy;
    float time;
    int lives;
};

class game {
public:
    game(m1::Tema1* t);

    void InitGame();

    void BrickIsGettingDistroyed(int i, int j, float deltaTimeSeconds);

    void DetectColision();
    void StartGame(float deltaTimeSeconds);
    void InputUpdateGame(float deltaTime);
    void OnKeyPressGame(int key);

    // Reset runtime state so we can return to editor and start a fresh run.
    void Reset();

    int blocks[9][17];

    // Expose these for simple HUD / flow control.
    bool IsGameOver() const { return gameOver; }
    int GetLives() const { return tries; }
    int GetScore() const { return score; }

    // Destroy all indestructible bricks (value7)
    void DestroyIndestructibles();

private:
    float blockSizeGame = 0;
    float leftMargin = 17;
    float rightMargin = 0;
    float topMargin = 0;
    float bottomMargin = 9;

    float blockLength = 0;
    float blockWidth = 0;
    float blockX = 0;
    float blockInitialX = 0;

    float ballRadius = 0;
    float ballX = 0;
    float ballY = 0;
    float ballInitialX = 0;
    float ballInitialY = 0;
    float ballSpeed = 0;
    float ballAngle = 0;

    int bricks[5][12] = {};
    Destroy destroy[5][12] = {};
    float brickWidth = 0;
    float brickLength = 0;
    glm::mat3 modelMatrix = glm::mat3(1);
    bool firstTime = false;
    bool space = false;
    bool gameOver = false;
    int tries = 0;
    int score = 0;

    m1::Tema1* tema1;
    gfxc::TextRenderer* textRenderer;

    struct Star
    {
        glm::vec2 pos;
        float speed;
        float size;
        glm::vec3 color;
    };

    std::vector<Star> stars;
    int starsCount =120;

    void InitStars();
    void UpdateStars(float deltaTimeSeconds);
    void RenderStars();
};