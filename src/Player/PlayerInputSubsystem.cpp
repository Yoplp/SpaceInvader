#include "Player/PlayerInputSubsystem.h"
#include "Core/SubsystemCollection.h"
#include "Core/Engine.h"
#include "Engine/InputSubsystem.h"
#include "raylib.h"

REGISTER_LOCAL_PLAYER_SUBSYSTEM(PlayerInputSubsystem)

void PlayerInputSubsystem::Initialize(SubsystemCollection& collection) {
    m_input = GetLocalPlayer().GetEngine().GetSubsystem<InputSubsystem>();

    
    BindKey(InputAction::MoveLeft, 0, KEY_LEFT);
    BindKey(InputAction::MoveLeft, 1, KEY_A);
    BindKey(InputAction::MoveRight, 0, KEY_RIGHT);
    BindKey(InputAction::MoveRight, 1, KEY_D);
    BindKey(InputAction::Fire, 0, KEY_SPACE);
    BindKey(InputAction::Confirm, 0, KEY_ENTER);
    BindKey(InputAction::Restart, 0, KEY_R);
    BindKey(InputAction::BackToMenu, 0, KEY_M);
}

void PlayerInputSubsystem::BindKey(InputAction action, int slot, int key) {
    m_bindings[static_cast<int>(action)][slot] = key;
}

//vérifier qu'une touche est down
bool PlayerInputSubsystem::IsActionDown(InputAction action) const {
    for (int i = 0; i < KEYS_PER_ACTION; i++) {
        int key = m_bindings[static_cast<int>(action)][i];
        if (key != KEY_NULL && m_input->IsDown(key)) {
            return true;   
        }
    }
    return false;
}
//vérifier qu'une touche est pressed
bool PlayerInputSubsystem::IsActionPressed(InputAction action) const {
    for (int slot = 0; slot < KEYS_PER_ACTION; slot++) {
        int key = m_bindings[static_cast<int>(action)][slot];
        if (key != KEY_NULL && m_input->IsPressed(key)) {
            return true;
        }
    }
    return false;
}
