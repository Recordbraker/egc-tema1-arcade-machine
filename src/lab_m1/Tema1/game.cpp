#include "lab_m1/Tema1/game.h"

#include <algorithm>

#include <cmath>

#include <iostream>

#include <random>

#include "lab_m1/Tema1/transform2D.h"

#include "lab_m1/Tema1/object2D.h"

game::game(m1::Tema1 * t): tema1(t) {
    firstTime = false;
    textRenderer = nullptr;
}

void game::Reset() {
    firstTime = false;
    space = false;
    gameOver = false;
    tries =0;
    score =0;

    for (int i =0; i <5; i++) {
        for (int j =0; j <12; j++) {
            destroy[i][j].startToDestroy = false;
            destroy[i][j].time =0.0f;
            destroy[i][j].lives =0;
        }
    }
}

void game::InitStars() {
    glm::ivec2 resolution = tema1->GetWindow()->GetResolution(true);
    stars.clear();
    stars.reserve((size_t)starsCount);

    std::mt19937 rng((unsigned)std::random_device{}());
    std::uniform_real_distribution<float> xDist(0.0f, (float)resolution.x);
    std::uniform_real_distribution<float> yDist(0.0f, (float)resolution.y);
    std::uniform_real_distribution<float> speedDist(resolution.y *0.05f, resolution.y *0.25f);
    std::uniform_real_distribution<float> sizeDist(2.0f,6.0f);
    std::uniform_real_distribution<float> cDist(0.6f,1.0f);

    for (int i =0; i < starsCount; i++) {
        Star s{};
        s.pos = glm::vec2(xDist(rng), yDist(rng));
        s.speed = speedDist(rng);
        s.size = sizeDist(rng);
        float c = cDist(rng);
        s.color = glm::vec3(c, c, c);
        stars.push_back(s);
    }
}

void game::UpdateStars(float deltaTimeSeconds) {
    if (stars.empty()) return;

    glm::ivec2 resolution = tema1->GetWindow()->GetResolution(true);

    for (auto& s : stars) {
        s.pos.y -= s.speed * deltaTimeSeconds;
        if (s.pos.y < -10.0f) {
            s.pos.y = (float)resolution.y +10.0f;
            s.pos.x = fmodf(s.pos.x +137.0f, (float)resolution.x);
        }
    }
}

void game::RenderStars() {
    if (stars.empty()) return;

    GLboolean depthWasEnabled = glIsEnabled(GL_DEPTH_TEST);
    glDisable(GL_DEPTH_TEST);

    for (const auto& s : stars) {
        glm::mat3 mm = glm::mat3(1);
        mm *= transform2D::Translate(s.pos.x - s.size *0.5f, s.pos.y - s.size *0.5f);
        mm *= transform2D::Scale(s.size, s.size);
        tema1->RenderMesh2D_Editor("starBox", "VertexColor", mm);
    }

    if (depthWasEnabled) {
        glEnable(GL_DEPTH_TEST);
    }
}

void game::InitGame() {
    glm::vec3 corner = glm::vec3(0,0,0);
    glm::ivec2 resolution = tema1->GetWindow()->GetResolution(true);

    if (!textRenderer) {
        textRenderer = new gfxc::TextRenderer(
            tema1 -> GetWindow() -> props.selfDir,
            resolution.x,
            resolution.y);
        textRenderer -> Load(PATH_JOIN(tema1 -> GetWindow() -> props.selfDir, RESOURCE_PATH::FONTS, "Hack-Bold.ttf"), 24);
    }

    space = false;
    tries = 3;
    score = 0;
    gameOver = false;

    blockSizeGame = std::max(20.0f, resolution.y /24.0f);
    ballRadius = std::max(10.0f, blockSizeGame *0.5f);

    const float marginX = std::max(6.0f, resolution.x *0.02f);
    const float marginY = std::max(6.0f, resolution.y *0.02f);

    const float playLeft = marginX;
    const float playRight = resolution.x - marginX;
    const float playBottom = std::max(10.0f, resolution.y *0.08f);
    const float playTop = resolution.y - marginY;

    const float bricksTopBand = std::max(1.0f, (playTop - playBottom) *0.35f);

    const float brickGap = std::max(1.0f, resolution.x *0.0015f);
    const float bricksAreaW = std::max(1.0f, (playRight - playLeft));
    const float bricksAreaH = std::max(1.0f, bricksTopBand);

    brickLength = std::max(10.0f, (bricksAreaW - (12.0f -1.0f) * brickGap) /12.0f);
    brickWidth = std::max(8.0f, (bricksAreaH - (5.0f -1.0f) * brickGap) /5.0f);

    leftMargin = 17;
    rightMargin = 0;
    bottomMargin = 9;
    topMargin = 0;

    for (int i =0; i <9; i++) {
        for (int j =0; j <17; j++) {
            if (blocks[i][j] !=0) {
                if (i < bottomMargin) bottomMargin = i;
                if (j +1 > rightMargin) rightMargin = j +1;
                if (i +1 > topMargin) topMargin = i +1;
                if (j < leftMargin) leftMargin = j;
            }
        }
    }

    blockLength = std::max(1.0f, (rightMargin - leftMargin) * blockSizeGame);
    blockWidth = std::max(1.0f, (topMargin - bottomMargin) * blockSizeGame);

    blockX = (playLeft + playRight) *0.5f - blockLength *0.5f;
    blockInitialX = blockX;

    ballX = blockX + blockLength *0.5f;
    ballY = playBottom + blockWidth + ballRadius;
    ballInitialX = ballX;
    ballInitialY = ballY;

    ballSpeed = 600;
    ballAngle =45.0f;

    Mesh * solidBlockGame = object2D1::CreateSquare("solidBlockGame", corner, blockSizeGame, glm::vec3(0.5, 0.5, 0.5), true);
    tema1 -> AddMeshToList_Editor(solidBlockGame);

    Mesh * brickOne = object2D1::CreateBrick("brickOne", corner, brickLength -5, brickWidth -5, glm::vec3(0.012f,0.420f,0.8f), true);
    tema1 -> AddMeshToList_Editor(brickOne);
    Mesh * brickTwo = object2D1::CreateBrick("brickTwo", corner, brickLength -5, brickWidth -5, glm::vec3(0.24f,0.8f,0.27f), true);
    tema1 -> AddMeshToList_Editor(brickTwo);
    Mesh * brickThree = object2D1::CreateBrick("brickThree", corner, brickLength -5, brickWidth -5, glm::vec3(1.0f,0.25f,0.25f), true);
    tema1 -> AddMeshToList_Editor(brickThree);
    Mesh * brickFour = object2D1::CreateBrick("brickFour", corner, brickLength -5, brickWidth -5, glm::vec3(1.0f,0.72f,0.24f), true);
    tema1 -> AddMeshToList_Editor(brickFour);
    Mesh * brickFive = object2D1::CreateBrick("brickFive", corner, brickLength -5, brickWidth -5, glm::vec3(0.8f,0.5f,0.0f), true);
    tema1 -> AddMeshToList_Editor(brickFive);
    Mesh * brickSix = object2D1::CreateBrick("brickSix", corner, brickLength -5, brickWidth -5, glm::vec3(0.6f,0.0f,0.9f), true);
    tema1 -> AddMeshToList_Editor(brickSix);
    Mesh * brickSeven = object2D1::CreateBrick("brickSeven", corner, brickLength -5, brickWidth -5, glm::vec3(0.4f,0.32f,0.4f), true);
    tema1 -> AddMeshToList_Editor(brickSeven);

    Mesh * ball = object2D1::CreateBall("ball", corner, ballRadius, glm::vec3(1, 1, 1), true);
    tema1 -> AddMeshToList_Editor(ball);

    {
        Mesh* star = object2D1::CreateSquare("starBox", corner,1.0f, glm::vec3(1,1,1), true);
        tema1->AddMeshToList_Editor(star);
    }

    InitStars();

    int sample[5][12] = {
        {1,1,1,1,1,1,1,1,1,1,1,1},
        {2,1,2,2,2,2,2,2,2,1,2,2},
        {3,3,3,3,7,7,3,3,3,3,3,2},
        {4,4,6,6,4,4,4,4,4,3,3,4},
        {5,5,6,6,5,5,5,4,5,5,5,5}
    };

    for (int i =0; i <5; i++) {
        for (int j =0; j <12; j++) {
            bricks[i][j] = sample[i][j];
            destroy[i][j].lives =0;
            destroy[i][j].time =0;
            destroy[i][j].startToDestroy = false;
        }
    }
}

void game::DestroyIndestructibles()
{
    for (int i =0; i <5; i++) {
        for (int j =0; j <12; j++) {
            if (bricks[i][j] ==7) {
                bricks[i][j] =0;
                destroy[i][j].startToDestroy = false;
                destroy[i][j].lives =0;
                destroy[i][j].time =0.0f;
            }
        }
    }
}

void game::BrickIsGettingDistroyed(int i, int j, float deltaTimeSeconds) {
    if (destroy[i][j].startToDestroy == false) {
        destroy[i][j].startToDestroy = true;
        destroy[i][j].lives =50;
        destroy[i][j].time =0.0f;
    }

    if (destroy[i][j].lives > 0) {
        destroy[i][j].time += deltaTimeSeconds;

        if (destroy[i][j].time >= 0.001f) {
            destroy[i][j].lives--;
            destroy[i][j].time = 0;
        }

        glm::ivec2 resolution = tema1->GetWindow()->GetResolution(true);
        const float marginX = std::max(6.0f, resolution.x *0.02f);
        const float marginY = std::max(6.0f, resolution.y *0.02f);
        const float playLeft = marginX;
        const float playRight = resolution.x - marginX;
        const float playBottom = std::max(10.0f, resolution.y *0.08f);
        const float playTop = resolution.y - marginY;

        const float bricksTopBand = std::max(1.0f, (playTop - playBottom) *0.35f);
        const float bricksY0 = playTop - bricksTopBand;

        const float brickGap = std::max(1.0f, resolution.x *0.0015f);
        const float bricksW =12.0f * brickLength + (12.0f -1.0f) * brickGap;
        const float bricksX0 = playLeft + std::max(0.0f, (playRight - playLeft - bricksW) *0.5f);

        modelMatrix = glm::mat3(1);
        modelMatrix *= transform2D::Translate(bricksX0 + j * (brickLength + brickGap) +
            (1.0f - destroy[i][j].lives / 50.0f) * brickLength / 2,
            bricksY0 + i * (brickWidth + brickGap) +
            (1.0f - destroy[i][j].lives / 50.0f) * brickWidth / 2);
        modelMatrix *= transform2D::Scale(destroy[i][j].lives / 50.0f, destroy[i][j].lives / 50.0f);
        tema1->RenderMesh2D_Editor("brickSeven", "VertexColor", modelMatrix);
    } else {
        bricks[i][j] = -1;
    }
}

void game::DetectColision() {
    glm::ivec2 resolution = tema1 -> GetWindow() -> GetResolution(true);

    const float marginX = std::max(6.0f, resolution.x *0.02f);
    const float marginY = std::max(6.0f, resolution.y *0.02f);

    const float playLeft = marginX;
    const float playRight = resolution.x - marginX;
    const float playBottom = std::max(10.0f, resolution.y *0.08f);
    const float playTop = resolution.y - marginY;

    const float bricksTopBand = std::max(1.0f, (playTop - playBottom) *0.35f);
    const float bricksY0 = playTop - bricksTopBand;
    const float bricksY1 = playTop;

    const float brickGap = std::max(1.0f, resolution.x *0.0015f);
    const float bricksW =12.0f * brickLength + (12.0f -1.0f) * brickGap;
    const float bricksX0 = playLeft + std::max(0.0f, (playRight - playLeft - bricksW) *0.5f);

    if (ballX + ballRadius > playRight) {
        ballAngle = glm::pi < float > () - ballAngle;
        ballX = playRight - ballRadius;
    }

    if (ballX - ballRadius < playLeft) {
        ballAngle = glm::pi < float > () - ballAngle;
        ballX = playLeft + ballRadius;
    }

    if (ballY + ballRadius > bricksY1) {
        ballAngle = -ballAngle;
        ballY = bricksY1 - ballRadius;
    }

    if (ballY - ballRadius < playBottom) {
        ballAngle = -ballAngle;
        ballY = playBottom + ballRadius;
        ballX = ballInitialX;
        ballY = ballInitialY;
        blockX = blockInitialX;
        tries--;
        space = false;
        std::cout << "Mai ai " << tries << " vieti!!!" << std::endl;
        if (tries <= 0) {
            gameOver = true;
            std::cout << "Ai pierdut" << std::endl;
        }
    }

    bool collisionFound = false;

    for (int i = 0; i < 5 && !collisionFound; i++) {
        for (int j = 0; j < 12 && !collisionFound; j++) {
            if (bricks[i][j] > 0) {
                float brickLeftMargin = bricksX0 + j * (brickLength + brickGap);
                float brickRightMargin = brickLeftMargin + brickLength;
                float brickBottomMargin = bricksY0 + i * (brickWidth + brickGap);
                float brickTopMargin = brickBottomMargin + brickWidth;

                if (ballX + ballRadius > brickLeftMargin &&
                    ballY > brickBottomMargin &&
                    ballY < brickTopMargin &&
                    ballX + ballRadius < brickRightMargin) {
                    ballAngle = glm::pi<float>() - ballAngle;
                    if (bricks[i][j] != 7) {
                        bricks[i][j]--;
                        if (bricks[i][j] == 0) {
                            destroy[i][j].startToDestroy = false;
                        }
                    }
                    ballX = brickLeftMargin - ballRadius;
                    collisionFound = true;
                } else if (ballX - ballRadius > brickLeftMargin &&
                    ballY > brickBottomMargin &&
                    ballY < brickTopMargin &&
                    ballX - ballRadius < brickRightMargin) {
                    ballAngle = glm::pi<float>() - ballAngle;
                    if (bricks[i][j] != 7) {
                        bricks[i][j]--;
                        if (bricks[i][j] == 0) {
                            destroy[i][j].startToDestroy = false;
                        }
                    }
                    ballX = brickRightMargin + ballRadius;
                    collisionFound = true;
                } else if (ballY + ballRadius < brickTopMargin &&
                    ballY + ballRadius > brickBottomMargin &&
                    ballX < brickRightMargin &&
                    ballX > brickLeftMargin) {
                    ballAngle = -ballAngle;
                    if (bricks[i][j] != 7) {
                        bricks[i][j]--;
                        if (bricks[i][j] == 0) {
                            destroy[i][j].startToDestroy = false;
                        }
                    }
                    ballY = brickBottomMargin - ballRadius;
                    collisionFound = true;
                } else if (ballY - ballRadius < brickTopMargin &&
                    ballY - ballRadius > brickBottomMargin &&
                    ballX < brickRightMargin &&
                    ballX > brickLeftMargin) {
                    ballAngle = -ballAngle;
                    if (bricks[i][j] != 7) {
                        bricks[i][j]--;
                        if (bricks[i][j] == 0) {
                            destroy[i][j].startToDestroy = false;
                        }
                    }
                    ballY = brickTopMargin + ballRadius;
                    collisionFound = true;
                }
            }
        }
    }

    if (collisionFound) {
        score++;
        std::cout << "Scorul este: " << score << std::endl;
    }

    const float paddleY0 = playBottom;
    const float paddleY1 = playBottom + blockWidth;
    const float paddleX0 = blockX;
    const float paddleX1 = blockX + blockLength;

    if (ballY - ballRadius < paddleY1 && ballY - ballRadius > paddleY0 &&
        ballX >= paddleX0 - ballRadius && ballX <= paddleX1 + ballRadius &&
        sin(ballAngle) <0) {
        float clampedX = std::max(paddleX0, std::min(ballX, paddleX1));
        float t = (clampedX - (paddleX0 + paddleX1) *0.5f) / (blockLength *0.5f);
        t = std::max(-1.0f, std::min(1.0f, t));
        ballAngle = glm::half_pi<float>() - t;
        ballY = paddleY1 + ballRadius;
    }

    if (ballY > paddleY0 && ballY < paddleY1) {
        if (ballX + ballRadius > paddleX0 && ballX < paddleX0 && cos(ballAngle) >0) {
            ballAngle = glm::pi<float>() - ballAngle;
            ballX = paddleX0 - ballRadius;
        }
        if (ballX - ballRadius < paddleX1 && ballX > paddleX1 && cos(ballAngle) <0) {
            ballAngle = glm::pi<float>() - ballAngle;
            ballX = paddleX1 + ballRadius;
        }
    }
}

void game::StartGame(float deltaTimeSeconds) {
    glm::ivec2 resolution = tema1 -> GetWindow() -> GetResolution(true);

    if (!firstTime) {
        InitGame();
        firstTime = true;
    }

    UpdateStars(deltaTimeSeconds);
    RenderStars();

    if (!gameOver) {
        DetectColision();
    }

    bool hasBreakable = false;
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 12; j++) {
            if (bricks[i][j] != 7 && bricks[i][j] > 0) {
                hasBreakable = true;
            }
        }
    }

    if (!hasBreakable) {
        gameOver = true;
        space = false;
    }

    if (textRenderer) {
        const float margin = std::max(10.0f, resolution.y *0.02f);
        const float fontScale = std::max(0.7f, resolution.y /720.0f);
        glm::vec3 color(1.0f,1.0f,1.0f);

        textRenderer->RenderText("Score: " + std::to_string(score), margin, resolution.y - margin *2, fontScale, color);
        textRenderer->RenderText("Lives: " + std::to_string(std::max(0, tries)), resolution.x - margin *10, resolution.y - margin *2, fontScale, color);

        if (gameOver) {
            std::string msg = (tries <=0) ? "Game Over (press R)" : "You Win (press R)";
            textRenderer->RenderText(msg, resolution.x *0.35f, resolution.y *0.5f, std::max(1.0f, fontScale *1.2f), glm::vec3(1,0.2f,0.2f));
        }
    }

    const float marginX = std::max(6.0f, resolution.x *0.02f);
    const float marginY = std::max(6.0f, resolution.y *0.02f);

    const float playLeft = marginX;
    const float playRight = resolution.x - marginX;
    const float playBottom = std::max(10.0f, resolution.y *0.08f);
    const float playTop = resolution.y - marginY;

    const float bricksTopBand = std::max(1.0f, (playTop - playBottom) *0.35f);
    const float bricksY0 = playTop - bricksTopBand;

    const float brickGap = std::max(1.0f, resolution.x *0.0015f);
    const float bricksW =12.0f * brickLength + (12.0f -1.0f) * brickGap;
    const float bricksX0 = playLeft + std::max(0.0f, (playRight - playLeft - bricksW) *0.5f);

    for (int i =0; i <9; i++) {
        for (int j =0; j <17; j++) {
            modelMatrix = glm::mat3(1);
            if (blocks[i][j] ==1) {
                modelMatrix *= transform2D::Translate(blockX + (j - leftMargin) * blockSizeGame,
                    playBottom + (i - bottomMargin) * blockSizeGame);
                tema1->RenderMesh2D_Editor("solidBlockGame", "VertexColor", modelMatrix);
            }
        }
    }

    for (int i =0; i <5; i++) {
        for (int j =0; j <12; j++) {
            modelMatrix = glm::mat3(1);
            modelMatrix *= transform2D::Translate(bricksX0 + j * (brickLength + brickGap), bricksY0 + i * (brickWidth + brickGap));
            if (bricks[i][j] == 1) {
                tema1 -> RenderMesh2D_Editor("brickOne", "VertexColor", modelMatrix);
            } else if (bricks[i][j] == 2) {
                tema1 -> RenderMesh2D_Editor("brickTwo", "VertexColor", modelMatrix);
            } else if (bricks[i][j] == 3) {
                tema1 -> RenderMesh2D_Editor("brickThree", "VertexColor", modelMatrix);
            } else if (bricks[i][j] == 4) {
                tema1 -> RenderMesh2D_Editor("brickFour", "VertexColor", modelMatrix);
            } else if (bricks[i][j] == 5) {
                tema1 -> RenderMesh2D_Editor("brickFive", "VertexColor", modelMatrix);
            } else if (bricks[i][j] == 6) {
                tema1 -> RenderMesh2D_Editor("brickSix", "VertexColor", modelMatrix);
            } else if (bricks[i][j] == 7) {
                tema1 -> RenderMesh2D_Editor("brickSeven", "VertexColor", modelMatrix);
            } else if (bricks[i][j] == 0) {
                BrickIsGettingDistroyed(i, j, deltaTimeSeconds);
            }
        }
    }

    if (!gameOver && space == true) {
        ballX += cos(ballAngle) * ballSpeed * deltaTimeSeconds;
        ballY += sin(ballAngle) * ballSpeed * deltaTimeSeconds;
    }

    modelMatrix = glm::mat3(1);
    modelMatrix *= transform2D::Translate(ballX, ballY);
    tema1 -> RenderMesh2D_Editor("ball", "VertexColor", modelMatrix);
}

void game::InputUpdateGame(float deltaTime) {
    if (gameOver) {
        return;
    }

    glm::ivec2 resolution = tema1 -> GetWindow() -> GetResolution(true);
    float speed = std::max(300.0f, resolution.x *1.2f);

    const float playLeft = std::max(10.0f, resolution.x *0.05f);
    const float playRight = resolution.x - std::max(10.0f, resolution.x *0.05f);

    if (space == true) {
        if (tema1 -> GetWindow() -> KeyHold(GLFW_KEY_LEFT) && blockX > playLeft) {
            blockX -= speed * deltaTime;
        }

        if (tema1 -> GetWindow() -> KeyHold(GLFW_KEY_RIGHT) && blockX + blockLength < playRight) {
            blockX += speed * deltaTime;
        }
    }
}

void game::OnKeyPressGame(int key) {
    if (key == GLFW_KEY_SPACE) {
        if (space == false && tries >0 && !gameOver) {
            space = true;
            ballAngle = glm::radians(45.0f);
        }
    }
}