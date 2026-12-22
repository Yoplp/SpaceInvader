#pragma once
#include "Core/Subsystem.h"
#include "raylib.h"   // pour le type Color

class WindowSubsystem : public EngineSubsystem {
public:
    const char* GetName() const override { return "WindowSubsystem"; }

    void Initialize(SubsystemCollection& collection) override;
    void Deinitialize() override;

    bool ShouldClose() const;
    float GetFrameTime() const;
    void BeginFrame();
    void EndFrame();

    // Fonctions de dessin 
    void DrawRect(float x, float y, float width, float height, Color color);
    void DrawLabel(const char* text, int x, int y, int fontSize, Color color);

    int GetWidth() const { return m_width; }

private:
    int m_width = 800;
    int m_height = 600;
};
