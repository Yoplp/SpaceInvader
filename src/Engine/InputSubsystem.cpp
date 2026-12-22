#include "Engine/InputSubsystem.h"
#include "Core/SubsystemCollection.h"
#include "Engine/WindowSubsystem.h"
#include "raylib.h"

REGISTER_ENGINE_SUBSYSTEM(InputSubsystem)

void InputSubsystem::Tick(float dt){
    for (int i=0;i<MAX_KEYS;i++){
        m_down[i] = IsKeyDown(i);
        m_pressed[i] = IsKeyPressed(i);

    };
};

bool InputSubsystem::IsDown(int key) const {
    return m_down[key];
};     
bool InputSubsystem::IsPressed(int key) const {
    return m_pressed[key];
};