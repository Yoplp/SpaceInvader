#include "World/FleetSubsystem.h"
#include "Core/SubsystemCollection.h"
#include "Core/Engine.h"
#include "Engine/WindowSubsystem.h"
#include "Engine/EventSubsystem.h"

REGISTER_WORLD_SUBSYSTEM(FleetSubsystem)

bool FleetSubsystem::ShouldCreateSubsystem(const void* outer) const {
    const World* world = static_cast<const World*>(outer);
    return world->GetType() == WorldType::Game;   
}

void FleetSubsystem::Initialize(SubsystemCollection& collection) {
    m_window = GetWorld().GetEngine().GetSubsystem<WindowSubsystem>();
    m_events = GetWorld().GetEngine().GetSubsystem<EventSubsystem>();

    for (int row = 0; row < ROWS; row++) {
        for (int col = 0; col < COLS; col++) {
            int index = row * COLS + col;

            m_aliens[index].active = true;
            m_aliens[index].x = 130.0f + (50.0f * col);
            m_aliens[index].y = 50.0f + (30.0f * row);

            if (row == 0) m_aliens[index].color = GREEN;
            else if (row == 1) m_aliens[index].color = YELLOW;
            else if (row == 2) m_aliens[index].color = MAGENTA;
            else if (row == 3) m_aliens[index].color = BLACK;
            else m_aliens[index].color = GRAY;
        }
    }
}

void FleetSubsystem::Tick(float dt) {
    if (GetWorld().IsGameOver()) return;

    m_stepTimer += dt;


    float interval = 0.05f + 0.45f * ((float)m_aliveCount / (float)MAX_ALIENS);
    if (m_stepTimer < interval) {
        return;   
    }
    m_stepTimer = 0.0f;   

    m_events->BroadcastFleetStep();

    // Un alien vivant touche-t-il un bord ?
    bool edgeHit = false;
    for (int i = 0; i < MAX_ALIENS; i++) {
        if (m_aliens[i].active) {
            if (m_aliens[i].x <= 0 || m_aliens[i].x + ALIEN_WIDTH >= m_window->GetWidth()) {
                edgeHit = true;
                break;
            }
        }
    }

    if (edgeHit) {
        if (m_state == FleetState::MovingRight) m_state = FleetState::MovingLeft;
        else m_state = FleetState::MovingRight;
    }

    float dx = 0.0f;
    if (m_state == FleetState::MovingRight) {
        dx = STEP_X;
    } else {
        dx = -STEP_X;
    }

    float dy = 0.0f;
    if (edgeHit) {
        dy = STEP_DOWN;
    }

    for (int i = 0; i < MAX_ALIENS; i++) {
        m_aliens[i].x += dx;
        m_aliens[i].y += dy;
    }
}

void FleetSubsystem::Draw() {
    for (int i = 0; i < MAX_ALIENS; i++) {
        if (m_aliens[i].active) {
            m_window->DrawRect(m_aliens[i].x, m_aliens[i].y, ALIEN_WIDTH, ALIEN_HEIGHT, m_aliens[i].color);
        }
    }
}

void FleetSubsystem::KillAlien(int index) {
    m_aliens[index].active = false;
    m_aliveCount--;
}
