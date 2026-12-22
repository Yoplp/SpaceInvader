#include "World/MenuSubsystem.h"
#include "Core/SubsystemCollection.h"
#include "Core/Engine.h"
#include "Engine/WindowSubsystem.h"
#include "Engine/SaveSubsystem.h"
#include "Player/PlayerInputSubsystem.h"

REGISTER_WORLD_SUBSYSTEM(MenuSubsystem)

bool MenuSubsystem::ShouldCreateSubsystem(const void* outer) const {
    const World* world = static_cast<const World*>(outer);
    return world->GetType() == WorldType::Menu;   
}

void MenuSubsystem::Initialize(SubsystemCollection& collection) {
    m_window = GetWorld().GetEngine().GetSubsystem<WindowSubsystem>();
    m_save = GetWorld().GetEngine().GetSubsystem<SaveSubsystem>();
    m_playerInput = GetWorld().GetEngine().GetLocalPlayer()->GetSubsystem<PlayerInputSubsystem>();
}

void MenuSubsystem::Tick(float dt) {
    if (m_playerInput->IsActionPressed(InputAction::Confirm)) {
        GetWorld().GetEngine().RequestWorld(WorldType::Game);
    }
}

void MenuSubsystem::Draw() {
    m_window->DrawLabel("SPACE INVADERS", 190, 180, 50, DARKGRAY);
    m_window->DrawLabel("Appuie sur Entree pour jouer", 250, 280, 20, DARKGRAY);
    m_window->DrawLabel(TextFormat("Meilleur score : %d", m_save->GetBestScore()), 300, 330, 20, GRAY);
    m_window->DrawLabel("F1 : sous-systemes actifs", 290, 380, 18, GRAY);
}
