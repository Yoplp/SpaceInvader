#include "World/ProjectileSubsystem.h"
#include "Core/SubsystemCollection.h"
#include "Core/Engine.h"
#include "Engine/WindowSubsystem.h"

REGISTER_WORLD_SUBSYSTEM(ProjectileSubsystem)

// verifie qu'on est bien dans game
bool ProjectileSubsystem::ShouldCreateSubsystem(const void* outer) const {
    
    const World* world = static_cast<const World*>(outer);
    return world->GetType() == WorldType::Game;   
}

void ProjectileSubsystem::Initialize(SubsystemCollection& collection) {
    // On choppe le pointeur de window
    m_window = GetWorld().GetEngine().GetSubsystem<WindowSubsystem>();
}

void ProjectileSubsystem::Tick(float dt) {
    if (GetWorld().IsGameOver()) return;

    for (int i = 0; i < MAX_PROJECTILES; i++) {
        if (m_pool[i].active) {
            m_pool[i].y -= SPEED * dt;
            if (m_pool[i].y + HEIGHT < 0) {
                m_pool[i].active = false;   // suppr projectil
            }
        }
    }
}

void ProjectileSubsystem::Draw() {
    for (int i = 0; i < MAX_PROJECTILES; i++) {
        if (m_pool[i].active) {
            m_window->DrawRect(m_pool[i].x, m_pool[i].y, WIDTH, HEIGHT, ORANGE);
        }
    }
}

bool ProjectileSubsystem::Fire(float x, float y) {
    for (int i = 0; i < MAX_PROJECTILES; i++) {
        if (!m_pool[i].active) {
            m_pool[i].active = true;
            m_pool[i].x = x;
            m_pool[i].y = y;
            return true;
        }
    }
    return false;
}
