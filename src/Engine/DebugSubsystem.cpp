#include "Engine/DebugSubsystem.h"
#include "Core/SubsystemCollection.h"
#include "Core/Engine.h"
#include "Engine/WindowSubsystem.h"
#include "Engine/InputSubsystem.h"
#include <iostream>

REGISTER_ENGINE_SUBSYSTEM(DebugSubsystem)

static const int PANEL_X = 470;
static const int LINE_HEIGHT = 18;
static const int FONT_SIZE = 16;

void DebugSubsystem::Initialize(SubsystemCollection& collection) {
    m_window = collection.InitializeDependency<WindowSubsystem>();
    m_input = collection.InitializeDependency<InputSubsystem>();
}

void DebugSubsystem::Tick(float dt) {
    // verifie si F1 et press ou pas pour togle
    if (m_input->IsPressed(KEY_F1)) {
        m_visible = !m_visible;
        if (m_visible) {
            PrintToLog();
        }
    }
}

int DebugSubsystem::DrawSection(const char* title, const SubsystemCollection& collection, int y) const {
    m_window->DrawLabel(title, PANEL_X + 10, y, FONT_SIZE, YELLOW);
    y += LINE_HEIGHT;
    for (Subsystem* sub : collection.GetInitializedSubsystems()) {
        m_window->DrawLabel(sub->GetName(), PANEL_X + 25, y, FONT_SIZE, WHITE);
        y += LINE_HEIGHT;
    }
    return y + 6;
}

void DebugSubsystem::Draw() {
    if (!m_visible) return;

    Engine& engine = GetEngine();

    // Fond noir semi-transparent 
    m_window->DrawRect((float)PANEL_X, 0.0f, 330.0f, 600.0f, Color{ 0, 0, 0, 200 });

    int y = 10;
    m_window->DrawLabel("[F1] Sous-systemes actifs", PANEL_X + 10, y, 18, GREEN);
    y += 28;

    y = DrawSection("Moteur (Engine)", engine.GetSubsystems(), y);

    y = DrawSection("LocalPlayer", engine.GetLocalPlayer()->GetSubsystems(), y);
    y = DrawSection(engine.GetWorld()->GetName(), engine.GetWorld()->GetSubsystems(), y);
}

void DebugSubsystem::PrintToLog() const {
    Engine& engine = GetEngine();

    std::cout << "[F1] Sous-systemes actifs " << std::endl;

    std::cout << "Engine :" << std::endl;
    for (Subsystem* sub : engine.GetSubsystems().GetInitializedSubsystems()) {
        std::cout << "   " << sub->GetName() << std::endl;
    }

    std::cout << "LocalPlayer :" << std::endl;
    for (Subsystem* sub : engine.GetLocalPlayer()->GetSubsystems().GetInitializedSubsystems()) {
        std::cout << "   " << sub->GetName() << std::endl;
    }

    std::cout << engine.GetWorld()->GetName() << " :" << std::endl;
    for (Subsystem* sub : engine.GetWorld()->GetSubsystems().GetInitializedSubsystems()) {
        std::cout << "   " << sub->GetName() << std::endl;
    }
}
