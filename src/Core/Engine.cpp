#include "Core/Engine.h"
#include "Engine/WindowSubsystem.h"
#include <iostream>

Engine::Engine() {
    // l'Engine  propriétaire de chaque sous-système moteur
    m_subsystems.InitializeAll(SubsystemLevel::Engine, this, "Engine");

    // ajout du joueur 
    m_localPlayer = std::make_unique<LocalPlayer>(*this);

    // ajout du monde
    LoadWorldNow(WorldType::Menu);
}

Engine::~Engine() {
    // Le monde 
    m_world.reset();

    // Le joueur
    m_localPlayer.reset();

    // Le moteur
    m_subsystems.DeinitializeAll();
}

// retourne le world
void Engine::RequestWorld(WorldType type) {
    m_hasPendingWorld = true;
    m_pendingWorld = type;
}

void Engine::LoadWorldNow(WorldType type) {
    // détruit l'ancien monde s'il existe 
    if (m_world) {
        std::cout << "Decharge " << m_world->GetName() << std::endl;
        m_world.reset();
    }
    // crée le monde
    m_world = std::make_unique<World>(*this, type);
    std::cout << m_world->GetName() << " charge " << std::endl;
}

void Engine::Run() {
    WindowSubsystem* window = GetSubsystem<WindowSubsystem>();

    while (!window->ShouldClose()) {
        float dt = window->GetFrameTime();

        // UPDATE
        m_subsystems.TickAll(dt);
        m_localPlayer->Tick(dt);
        m_world->Tick(dt);

        // DRAW 
        window->BeginFrame();
        m_world->Draw();
        m_localPlayer->Draw();
        m_subsystems.DrawAll();
        window->EndFrame();

        //  TRANSITION DE MONDE entre deux frames
        if (m_hasPendingWorld) {
            m_hasPendingWorld = false;
            LoadWorldNow(m_pendingWorld);
        }
    }
}
