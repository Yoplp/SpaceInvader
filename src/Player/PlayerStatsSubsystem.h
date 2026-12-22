#pragma once
#include "Core/Subsystem.h"
#include "Engine/EventSubsystem.h"

class WindowSubsystem;

class PlayerStatsSubsystem : public LocalPlayerSubsystem, public GameEventListener {
public:
    const char* GetName() const override { return "PlayerStatsSubsystem"; }

    void Initialize(SubsystemCollection& collection) override;
    void Deinitialize() override;
    void Draw() override;

    void OnAlienDestroyed() override;
    void OnGameEnded(bool victory) override;

private:
    int m_aliensKilled = 0;
    int m_gamesPlayed = 0;

    WindowSubsystem* m_window = nullptr;
    EventSubsystem* m_events = nullptr;
};
