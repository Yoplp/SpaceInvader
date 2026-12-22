#pragma once
#include "Core/Subsystem.h"

class WindowSubsystem;
class EventSubsystem;
class PlayerInputSubsystem;
class ProjectileSubsystem;

class CannonSubsystem : public WorldSubsystem {
public:
    static constexpr float FIRE_INTERVAL = 0.5f;

    const char* GetName() const override { return "CannonSubsystem"; }

    bool ShouldCreateSubsystem(const void* outer) const override;
    void Initialize(SubsystemCollection& collection) override;
    void Tick(float dt) override;
    void Draw() override;

private:
    
    WindowSubsystem* m_window = nullptr;
    EventSubsystem* m_events = nullptr;
    PlayerInputSubsystem* m_playerInput = nullptr;  
    ProjectileSubsystem* m_projectiles = nullptr;
};
