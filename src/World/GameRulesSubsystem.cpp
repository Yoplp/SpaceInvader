#include "World/GameRulesSubsystem.h"
#include "Core/SubsystemCollection.h"
#include "Core/Engine.h"
#include "Engine/WindowSubsystem.h"
#include "Engine/EventSubsystem.h"
#include "Engine/SaveSubsystem.h"
#include "Player/PlayerInputSubsystem.h"
#include "World/FleetSubsystem.h"
#include "World/ScoreSubsystem.h"

REGISTER_WORLD_SUBSYSTEM(GameRulesSubsystem)

bool GameRulesSubsystem::ShouldCreateSubsystem(const void* outer) const {
    const World* world = static_cast<const World*>(outer);
    return world->GetType() == WorldType::Game;
}

void GameRulesSubsystem::Initialize(SubsystemCollection& collection) {
    m_fleet = collection.InitializeDependency<FleetSubsystem>();
    m_score = collection.InitializeDependency<ScoreSubsystem>();

    m_window = GetWorld().GetEngine().GetSubsystem<WindowSubsystem>();
    m_events = GetWorld().GetEngine().GetSubsystem<EventSubsystem>();
    m_save = GetWorld().GetEngine().GetSubsystem<SaveSubsystem>();
    m_playerInput = GetWorld().GetEngine().GetLocalPlayer()->GetSubsystem<PlayerInputSubsystem>();
}

void GameRulesSubsystem::Tick(float dt) {
    if (m_state != GameState::Playing) {
        // partie fini
        if (m_playerInput->IsActionPressed(InputAction::Restart)) {
            GetWorld().GetEngine().RequestWorld(WorldType::Game);
        } else if (m_playerInput->IsActionPressed(InputAction::BackToMenu)) {
            GetWorld().GetEngine().RequestWorld(WorldType::Menu);
        }
        return;
    }

    
    if (m_fleet->GetAliveCount() == 0) {
        EndGame(GameState::Won);
        return;
    }

    //defaite
    const Cannon& cannon = GetWorld().GetCannon();
    for (int i = 0; i < FleetSubsystem::MAX_ALIENS; i++) {
        const Alien& alien = m_fleet->GetAlien(i);
        if (alien.active && alien.y + FleetSubsystem::ALIEN_HEIGHT >= cannon.y) {
            EndGame(GameState::Lost);
            return;
        }
    }
}

void GameRulesSubsystem::EndGame(GameState result) {
    m_state = result;
    GetWorld().SetGameOver(true);   

    // envoie du score
    m_save->SubmitScore(m_score->GetScore());

    // envoie dans le bus avec ture ou false
    m_events->BroadcastGameEnded(result == GameState::Won);
}

void GameRulesSubsystem::Draw() {
    m_window->DrawLabel(TextFormat("Aliens restants : %d/%d", m_fleet->GetAliveCount(), FleetSubsystem::MAX_ALIENS),
                        20, 20, 20, DARKGRAY);

    if (m_state == GameState::Won) {
        m_window->DrawLabel("Victoire", 280, 350, 60, DARKGRAY);
    } else if (m_state == GameState::Lost) {
        m_window->DrawLabel("Defaite", 280, 350, 60, DARKGRAY);
    }

    if (m_state != GameState::Playing) {
        m_window->DrawLabel("R : rejouer    M : menu", 260, 420, 20, DARKGRAY);
    }
}
