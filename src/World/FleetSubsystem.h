#pragma once
#include "Core/Subsystem.h"
#include "raylib.h"

class WindowSubsystem;
class EventSubsystem;

struct Alien {
    bool active = false;
    float x = 0.0f;
    float y = 0.0f;
    Color color = GRAY;
};

// états
enum class FleetState {
    MovingRight,
    MovingLeft
};

class FleetSubsystem : public WorldSubsystem {
public:
    static const int ROWS = 5;
    static const int COLS = 11;
    static const int MAX_ALIENS = ROWS * COLS;
    static constexpr float ALIEN_WIDTH = 40.0f;
    static constexpr float ALIEN_HEIGHT = 20.0f;
    static constexpr float STEP_X = 10.0f;
    static constexpr float STEP_DOWN = 18.0f;

    const char* GetName() const override { return "FleetSubsystem"; }

    bool ShouldCreateSubsystem(const void* outer) const override;
    void Initialize(SubsystemCollection& collection) override;
    void Tick(float dt) override;
    void Draw() override;

    Alien& GetAlien(int index) { return m_aliens[index]; }
    int GetAliveCount() const { return m_aliveCount; }
    void KillAlien(int index);

private:
    Alien m_aliens[MAX_ALIENS];
    int m_aliveCount = MAX_ALIENS;
    FleetState m_state = FleetState::MovingRight;
    float m_stepTimer = 0.0f;

    WindowSubsystem* m_window = nullptr;
    EventSubsystem* m_events = nullptr;
};
