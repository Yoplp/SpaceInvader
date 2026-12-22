#include "Player/PlayerStatsSubsystem.h"
#include "Core/SubsystemCollection.h"
#include "Core/Engine.h"
#include "Engine/WindowSubsystem.h"

REGISTER_LOCAL_PLAYER_SUBSYSTEM(PlayerStatsSubsystem)

void PlayerStatsSubsystem::Initialize(SubsystemCollection& collection) {
    m_window = GetLocalPlayer().GetEngine().GetSubsystem<WindowSubsystem>();
    m_events = GetLocalPlayer().GetEngine().GetSubsystem<EventSubsystem>();
    m_events->Subscribe(this);
}

void PlayerStatsSubsystem::Deinitialize() {
    m_events->Unsubscribe(this);
}

void PlayerStatsSubsystem::OnAlienDestroyed() {
    m_aliensKilled++;
}

void PlayerStatsSubsystem::OnGameEnded(bool victory) {
    m_gamesPlayed++;
}

void PlayerStatsSubsystem::Draw() {
    m_window->DrawLabel(TextFormat("Session : %d aliens detruits, %d parties jouees", m_aliensKilled, m_gamesPlayed), 20, 570, 18, GRAY);
}
