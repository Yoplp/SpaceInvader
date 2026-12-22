#include "World/ScoreSubsystem.h"
#include "Core/SubsystemCollection.h"
#include "Core/Engine.h"
#include "Engine/WindowSubsystem.h"
#include "Engine/SaveSubsystem.h"

REGISTER_WORLD_SUBSYSTEM(ScoreSubsystem)

bool ScoreSubsystem::ShouldCreateSubsystem(const void* outer) const {
    const World* world = static_cast<const World*>(outer);
    return world->GetType() == WorldType::Game;
}

void ScoreSubsystem::Initialize(SubsystemCollection& collection) {
    m_window = GetWorld().GetEngine().GetSubsystem<WindowSubsystem>();
    m_save = GetWorld().GetEngine().GetSubsystem<SaveSubsystem>();
    m_events = GetWorld().GetEngine().GetSubsystem<EventSubsystem>();

    m_events->Subscribe(this);
}

void ScoreSubsystem::Deinitialize() {
    m_events->Unsubscribe(this);
}

void ScoreSubsystem::OnAlienDestroyed() {
    m_score += POINTS_PER_ALIEN;
}

void ScoreSubsystem::Draw() {
    m_window->DrawLabel(TextFormat("Score : %d", m_score), 20, 50, 20, DARKGRAY);
    m_window->DrawLabel(TextFormat("Meilleur : %d", m_save->GetBestScore()), 20, 80, 20, DARKGRAY);
}
