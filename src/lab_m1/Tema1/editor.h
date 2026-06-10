#pragma once

#include <string>

#include "Tema1.h"
#include "core/gpu/mesh.h"
#include "utils/glm_utils.h"

namespace m1 { class Tema1; }

class editor {
public:
    editor(m1::Tema1* t);

    void InitEditor();
    void StartEditor();
    bool isConex();
    bool VerifyConstrains();
    void MouseMoveEditor(int mouseX, int mouseY);
    void MouseBtnPressEditor(int mouseX, int mouseY, int button);
    void MouseBtnReleaseEditor(int mouseX, int mouseY, int button);

    // Reset transient editor state when returning from game.
    void Reset();

    int blocks[9][17];
    bool gameStarted;

protected:
    glm::mat3 modelMatrix = glm::mat3(1);
    float translateX = 0;
    float translateY = 0;

    float blockSize = 0;
    float squareSide = 0;
    float blockAreaSize = 0;
    float triesSize = 0;

    float tries = 0;
    bool isDragging = false;
    glm::vec2 mousePos = glm::vec2(0, 0);
    glm::vec2 blockPosition = glm::vec2(0, 0);

    bool gameCanStart = false;


    m1::Tema1* tema1;

};