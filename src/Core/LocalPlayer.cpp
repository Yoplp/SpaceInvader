#include "Core/LocalPlayer.h"

LocalPlayer::LocalPlayer(Engine& engine)
    : m_engine(engine) {
    m_subsystems.InitializeAll(SubsystemLevel::LocalPlayer, this, "LocalPlayer");
}

LocalPlayer::~LocalPlayer() {
    m_subsystems.DeinitializeAll();
}

void LocalPlayer::Tick(float dt) {
    m_subsystems.TickAll(dt);
}

void LocalPlayer::Draw() {
    m_subsystems.DrawAll();
}
