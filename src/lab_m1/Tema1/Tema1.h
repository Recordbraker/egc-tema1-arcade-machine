#pragma once

#include "components/simple_scene.h"

class editor;
class game;

namespace m1 {
    class Tema1 : public gfxc::SimpleScene {
    public:
        Tema1();
        ~Tema1();

        void Init() override;

    private:
        void FrameStart() override;
        void Update(float deltaTimeSeconds) override;
        void FrameEnd() override;

        void OnInputUpdate(float deltaTime, int mods) override;
        void OnKeyPress(int key, int mods) override;
        void OnKeyRelease(int key, int mods) override;
        void OnMouseMove(int mouseX, int mouseY, int deltaX, int deltaY) override;
        void OnMouseBtnPress(int mouseX, int mouseY, int button, int mods) override;
        void OnMouseBtnRelease(int mouseX, int mouseY, int button, int mods) override;
        void OnMouseScroll(int mouseX, int mouseY, int offsetX, int offsetY) override;
        void OnWindowResize(int width, int height) override;

    public:
        glm::ivec2 GetWindowResolution() {
            return window->GetResolution();
        }

        WindowObject* GetWindow() { return window; }

        void RenderMesh2D_Editor(const std::string& meshName, const std::string& shaderName, const glm::mat3& modelMatrix) {
            RenderMesh2D(meshes[meshName], shaders[shaderName], modelMatrix);
        }

        void AddMeshToList_Editor(Mesh* mesh) {
            AddMeshToList(mesh);
        }

    private:
        editor* editorInstance;
        game* gameInstance;
    };
}