#pragma once
#include "Core/Subsystem.h"

class InputSubsystem : public EngineSubsystem {
public:
    const char* GetName() const override { return "InputSubsystem"; }

    // Appelé par TickAll 
    void Tick(float dt) override;

    bool IsDown(int key) const;      // touche maintenue
    bool IsPressed(int key) const;   // touche appuyée à la frame 

private:
    static const int MAX_KEYS = 400; 
    bool m_down[MAX_KEYS] = {};
    bool m_pressed[MAX_KEYS] = {};
};