#pragma once
#include "Core/Subsystem.h"
#include "Engine/EventSubsystem.h"
#include "Engine/AssetSubsystem.h"   
#include "raylib.h"

class AudioSubsystem : public EngineSubsystem, public GameEventListener {
public:
    const char* GetName() const override { return "AudioSubsystem"; }

    void Initialize(SubsystemCollection& collection) override;
    void Deinitialize() override;

    // Joue un son 
    void Play(const Sound& sound);
    void Play(SoundId id);

    // Réactions aux événements 
    void OnShotFired() override;
    void OnAlienDestroyed() override;
    void OnFleetStep() override;
    void OnGameEnded(bool victory) override;

private:
    EventSubsystem* m_events = nullptr;
};
