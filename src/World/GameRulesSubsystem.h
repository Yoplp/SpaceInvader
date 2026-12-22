#pragma once
#include "Core/Subsystem.h"

class WindowSubsystem;
class EventSubsystem;
class SaveSubsystem;
class PlayerInputSubsystem;
class FleetSubsystem;
class ScoreSubsystem;

enum class GameState {
    Playing,
    Won,
    Lost
};

class GameRulesSubsystem : public WorldSubsystem {
public:
    const char* GetName() const override { return "GameRulesSubsystem"; }

    bool ShouldCreateSubsystem(const void* outer) const override;
    void Initialize(SubsystemCollection& collection) override;
    void Tick(float dt) override;
    void Draw() override;

private:
    void EndGame(GameState result);

    GameState m_state = GameState::Playing;

    WindowSubsystem* m_window = nullptr;
    EventSubsystem* m_events = nullptr;
    SaveSubsystem* m_save = nullptr;
    PlayerInputSubsystem* m_playerInput = nullptr;
    FleetSubsystem* m_fleet = nullptr;
    ScoreSubsystem* m_score = nullptr;
};
