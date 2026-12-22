#pragma once
#include "Core/Subsystem.h"

class WindowSubsystem;
class InputSubsystem;
class SubsystemCollection;

// F1 affiche la liste des sous-systèmes 
class DebugSubsystem : public EngineSubsystem {
public:
    const char* GetName() const override { return "DebugSubsystem"; }

    void Initialize(SubsystemCollection& collection) override;
    void Tick(float dt) override;
    void Draw() override;

private:
    void PrintToLog() const;
    // Dessine un titre puis le nom de chaque sous-système de la collection.
    int DrawSection(const char* title, const SubsystemCollection& collection, int y) const;

    bool m_visible = false;
    WindowSubsystem* m_window = nullptr;
    InputSubsystem* m_input = nullptr;
};
