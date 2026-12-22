#pragma once
#include "Core/Subsystem.h"

class EventSubsystem;
class ProjectileSubsystem;
class FleetSubsystem;

class CollisionSubsystem : public WorldSubsystem {
public:
    const char* GetName() const override { return "CollisionSubsystem"; }

    bool ShouldCreateSubsystem(const void* outer) const override;
    void Initialize(SubsystemCollection& collection) override;
    void Tick(float dt) override;

private:
    EventSubsystem* m_events = nullptr;
    ProjectileSubsystem* m_projectiles = nullptr;
    FleetSubsystem* m_fleet = nullptr;
};
