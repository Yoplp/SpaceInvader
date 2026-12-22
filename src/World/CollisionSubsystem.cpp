#include "World/CollisionSubsystem.h"
#include "Core/SubsystemCollection.h"
#include "Core/Engine.h"
#include "Engine/EventSubsystem.h"
#include "World/ProjectileSubsystem.h"
#include "World/FleetSubsystem.h"

REGISTER_WORLD_SUBSYSTEM(CollisionSubsystem)

bool CollisionSubsystem::ShouldCreateSubsystem(const void* outer) const {
    const World* world = static_cast<const World*>(outer);
    return world->GetType() == WorldType::Game;
}

void CollisionSubsystem::Initialize(SubsystemCollection& collection) {
    m_projectiles = collection.InitializeDependency<ProjectileSubsystem>();
    m_fleet = collection.InitializeDependency<FleetSubsystem>();

    m_events = GetWorld().GetEngine().GetSubsystem<EventSubsystem>();
}

void CollisionSubsystem::Tick(float dt) {
    if (GetWorld().IsGameOver()) return;

    for (int a = 0; a < FleetSubsystem::MAX_ALIENS; a++) {
        Alien& alien = m_fleet->GetAlien(a);
        if (!alien.active) continue;   // suivant si alien tué

        Rectangle boxAlien = { alien.x, alien.y, FleetSubsystem::ALIEN_WIDTH, FleetSubsystem::ALIEN_HEIGHT };

        for (int p = 0; p < ProjectileSubsystem::MAX_PROJECTILES; p++) {
            Projectile& projectile = m_projectiles->GetProjectile(p);
            if (!projectile.active) continue; // suivant si projectile pas actif

            Rectangle boxProjectile = { projectile.x, projectile.y, ProjectileSubsystem::WIDTH, ProjectileSubsystem::HEIGHT };

            if (CheckCollisionRecs(boxAlien, boxProjectile)) {
                
                projectile.active = false;
                m_fleet->KillAlien(a);
                m_events->BroadcastAlienDestroyed();
                break;  
            }
        }
    }
}
