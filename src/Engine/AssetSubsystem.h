#pragma once
#include "Core/Subsystem.h"
#include "raylib.h"

// sons
enum class SoundId {
    Laser,
    AlienDeath,
    Step,
    Win,
    Lose,
};

class AssetSubsystem : public EngineSubsystem {
public:

    const char* GetName() const override { return "AssetSubsystem"; }

    void Initialize(SubsystemCollection& collection) override;
    void Deinitialize() override;

    const Sound& GetSound(SoundId id) const;

private:
    // Tableau de sons
    Sound m_sounds[5] = {};
};
