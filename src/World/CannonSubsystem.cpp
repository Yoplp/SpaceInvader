#include "World/CannonSubsystem.h"
#include "Core/SubsystemCollection.h"
#include "Core/Engine.h"
#include "Engine/WindowSubsystem.h"
#include "Engine/EventSubsystem.h"
#include "Player/PlayerInputSubsystem.h"
#include "World/ProjectileSubsystem.h"

REGISTER_WORLD_SUBSYSTEM(CannonSubsystem)

bool CannonSubsystem::ShouldCreateSubsystem(const void* outer) const {
    const World* world = static_cast<const World*>(outer);
    return world->GetType() == WorldType::Game;
}

void CannonSubsystem::Initialize(SubsystemCollection& collection) {
    
    m_projectiles = collection.InitializeDependency<ProjectileSubsystem>();

    m_window = GetWorld().GetEngine().GetSubsystem<WindowSubsystem>();
    m_events = GetWorld().GetEngine().GetSubsystem<EventSubsystem>();
    m_playerInput = GetWorld().GetEngine().GetLocalPlayer()->GetSubsystem<PlayerInputSubsystem>();
}

void CannonSubsystem::Tick(float dt) {
    if (GetWorld().IsGameOver()) return;  

    Cannon& cannon = GetWorld().GetCannon();

    if (cannon.fireCooldown > 0.0f) {
        cannon.fireCooldown -= dt;
    }

   
    bool left = m_playerInput->IsActionDown(InputAction::MoveLeft);
    bool right = m_playerInput->IsActionDown(InputAction::MoveRight);

    if (left && cannon.x > 0) {
        cannon.x -= cannon.speed * dt;
    } else if (right && cannon.x < m_window->GetWidth() - cannon.width) {
        cannon.x += cannon.speed * dt;
    }

    // Tir
    if (m_playerInput->IsActionDown(InputAction::Fire) && cannon.fireCooldown <= 0.0f) {
        float bulletX = cannon.x + cannon.width / 2 - ProjectileSubsystem::WIDTH / 2;
        float bulletY = cannon.y - ProjectileSubsystem::HEIGHT;

        if (m_projectiles->Fire(bulletX, bulletY)) {
            cannon.fireCooldown = FIRE_INTERVAL;
            m_events->BroadcastShotFired();
        }
    }
}

void CannonSubsystem::Draw() {
    const Cannon& cannon = GetWorld().GetCannon();
    m_window->DrawRect(cannon.x, cannon.y, cannon.width, cannon.height, RED);
}
