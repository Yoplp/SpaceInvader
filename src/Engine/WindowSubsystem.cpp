#include "Engine/WindowSubsystem.h"
#include "Core/SubsystemCollection.h"
#include "raylib.h"

// Une seule ligne pour enregistrer le sous-système : Engine et main() ne changent pas
REGISTER_ENGINE_SUBSYSTEM(WindowSubsystem)

void WindowSubsystem::Initialize(SubsystemCollection& collection) {
    InitWindow(m_width, m_height, "Space Invaders - TP2");
    SetTargetFPS(60);
}

void WindowSubsystem::Deinitialize() {
    CloseWindow();
}

bool WindowSubsystem::ShouldClose() const {
    return WindowShouldClose();
}

float WindowSubsystem::GetFrameTime() const {
    // Raylib 
    return ::GetFrameTime();
}

void WindowSubsystem::BeginFrame() {
    BeginDrawing();
    ClearBackground(RAYWHITE);
}

void WindowSubsystem::EndFrame() {
    EndDrawing();
}

void WindowSubsystem::DrawRect(float x, float y, float width, float height, Color color) {
    DrawRectangle((int)x, (int)y, (int)width, (int)height, color);
}

void WindowSubsystem::DrawLabel(const char* text, int x, int y, int fontSize, Color color) {
    DrawText(text, x, y, fontSize, color);
}
