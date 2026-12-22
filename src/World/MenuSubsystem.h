#pragma once
#include "Core/Subsystem.h"

class WindowSubsystem;
class SaveSubsystem;
class PlayerInputSubsystem;

class MenuSubsystem : public WorldSubsystem {
public:
    const char* GetName() const override { return "MenuSubsystem"; }

    bool ShouldCreateSubsystem(const void* outer) const override;
    void Initialize(SubsystemCollection& collection) override;
    void Tick(float dt) override;
    void Draw() override;

private:
    WindowSubsystem* m_window = nullptr;
    SaveSubsystem* m_save = nullptr;
    PlayerInputSubsystem* m_playerInput = nullptr;
};
