#pragma once
#include "Core/Subsystem.h"
#include "Engine/EventSubsystem.h"

class WindowSubsystem;
class SaveSubsystem;

class ScoreSubsystem : public WorldSubsystem, public GameEventListener {
public:
    static const int POINTS_PER_ALIEN = 10;

    const char* GetName() const override { return "ScoreSubsystem"; }

    bool ShouldCreateSubsystem(const void* outer) const override;
    void Initialize(SubsystemCollection& collection) override;
    void Deinitialize() override;
    void Draw() override;

    void OnAlienDestroyed() override;

    int GetScore() const { return m_score; }

private:
    int m_score = 0;

    WindowSubsystem* m_window = nullptr;
    SaveSubsystem* m_save = nullptr;
    EventSubsystem* m_events = nullptr;
};
