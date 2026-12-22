#pragma once
#include "Core/SubsystemCollection.h"
#include "Core/LocalPlayer.h"
#include "Core/World.h"
#include <memory>

class Engine {
public:
    // Constructeur 
    Engine();
    // Destructeur 
    ~Engine();

    // La boucle principale du jeu
    void Run();

    // Demande un changement de monde
    void RequestWorld(WorldType type);

    World* GetWorld() const { return m_world.get(); }
    LocalPlayer* GetLocalPlayer() const { return m_localPlayer.get(); }

    // liste les sous-systèmes actifs
    const SubsystemCollection& GetSubsystems() const { return m_subsystems; }

    // Accès à un sous-système moteur
    template<typename T>
    T* GetSubsystem() const {
        return m_subsystems.GetSubsystem<T>();
    }

private:
    void LoadWorldNow(WorldType type);

    SubsystemCollection m_subsystems;
    std::unique_ptr<LocalPlayer> m_localPlayer;   
    std::unique_ptr<World> m_world;               // un seul World actif

    bool m_hasPendingWorld = false;
    WorldType m_pendingWorld = WorldType::Menu;
};
