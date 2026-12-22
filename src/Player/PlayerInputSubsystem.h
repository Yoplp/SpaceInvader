#pragma once
#include "Core/Subsystem.h"

class InputSubsystem;


enum class InputAction {
    MoveLeft,
    MoveRight,
    Fire,
    Confirm,      //lancer la partie
    Restart,      
    BackToMenu,  
    Count
};


class PlayerInputSubsystem : public LocalPlayerSubsystem {
public:
    static const int KEYS_PER_ACTION = 2;   

    const char* GetName() const override { return "PlayerInputSubsystem"; }

    void Initialize(SubsystemCollection& collection) override;

    void BindKey(InputAction action, int slot, int key);

    bool IsActionDown(InputAction action) const;    
    bool IsActionPressed(InputAction action) const;   

private:
    // m_bindings[action][slot] = touche
    int m_bindings[static_cast<int>(InputAction::Count)][KEYS_PER_ACTION] = {};
    InputSubsystem* m_input = nullptr;
};
