#include "lab_m1/Tema1/Tema1.h"
#include "editor.h"
#include "game.h"

using namespace m1;

Tema1::Tema1() {
    editorInstance = nullptr;
    gameInstance = nullptr;
}

Tema1::~Tema1() {
    delete editorInstance;
    delete gameInstance;
}

void Tema1::Init() {
    glm::ivec2 resolution = window->GetResolution();
    auto camera = GetSceneCamera();
    camera->SetOrthographic(0, (float)resolution.x, 0, (float)resolution.y, 0.01f, 400);
    camera->SetPosition(glm::vec3(0, 0, 50));
    camera->SetRotation(glm::vec3(0, 0, 0));
    camera->Update();
    GetCameraInput()->SetActive(false);

    editorInstance = new editor(this);
    gameInstance = new game(this);
    editorInstance->InitEditor();
    gameInstance->InitGame();
}

void Tema1::FrameStart()
{
    glClearColor(0, 0, 0, 1);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glm::ivec2 resolution = window->GetResolution();
    glViewport(0, 0, resolution.x, resolution.y);
}

void Tema1::Update(float deltaTimeSeconds) {

    if (!editorInstance->gameStarted) {
        editorInstance->StartEditor();
    } else {
        for (int i = 0; i < 9; i++) {
            for (int j = 0; j < 17; j++) {
                gameInstance->blocks[i][j] = editorInstance->blocks[i][j];
            }
        }
        gameInstance->StartGame(deltaTimeSeconds);
    }
}

void Tema1::FrameEnd()
{
}

void Tema1::OnInputUpdate(float deltaTime, int mods) {
    if (editorInstance->gameStarted) {
        gameInstance->InputUpdateGame(deltaTime);
    }
}

void Tema1::OnKeyPress(int key, int mods) {
    if (editorInstance->gameStarted) {
        if (key == GLFW_KEY_R) {
            if (gameInstance) {
                gameInstance->Reset();
            }
            return;
        }

        if (key == GLFW_KEY_P) {
            if (gameInstance) {
                gameInstance->DestroyIndestructibles();
            }
            return;
        }

        gameInstance->OnKeyPressGame(key);
    }
}

void Tema1::OnKeyRelease(int key, int mods)
{
    // Add key release event
}

void Tema1::OnMouseMove(int mouseX, int mouseY, int deltaX, int deltaY) {
    if (!editorInstance->gameStarted) {
        editorInstance->MouseMoveEditor(mouseX, mouseY);
    }
}

void Tema1::OnMouseBtnPress(int mouseX, int mouseY, int button, int mods) {
    if (!editorInstance->gameStarted) {
        editorInstance->MouseBtnPressEditor(mouseX, mouseY, button);
    }
}

void Tema1::OnMouseBtnRelease(int mouseX, int mouseY, int button, int mods) {
    if (!editorInstance->gameStarted) {
        editorInstance->MouseBtnReleaseEditor(mouseX, mouseY, button);
    }
}

void Tema1::OnMouseScroll(int mouseX, int mouseY, int offsetX, int offsetY)
{
}

void Tema1::OnWindowResize(int width, int height)
{
}