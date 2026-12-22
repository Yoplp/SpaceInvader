#pragma once
#include "Core/Subsystem.h"

class WindowSubsystem;


struct Projectile {
    bool active = false;
    float x = 0.0f;
    float y = 0.0f;
};

// liste projectiles de taille fixe 
class ProjectileSubsystem : public WorldSubsystem {
public:
    static const int MAX_PROJECTILES = 10;
    static constexpr float SPEED = 300.0f;
    static constexpr float WIDTH = 7.0f;
    static constexpr float HEIGHT = 20.0f;

    const char* GetName() const override { return "ProjectileSubsystem"; }

    bool ShouldCreateSubsystem(const void* outer) const override;
    void Initialize(SubsystemCollection& collection) override;
    void Tick(float dt) override;
    void Draw() override;

    bool Fire(float x, float y);

    Projectile& GetProjectile(int index) { return m_pool[index]; }

private:
    Projectile m_pool[MAX_PROJECTILES];
    WindowSubsystem* m_window = nullptr;
};
