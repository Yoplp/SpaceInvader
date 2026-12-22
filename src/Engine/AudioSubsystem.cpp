#include "Engine/AudioSubsystem.h"
#include "Core/SubsystemCollection.h"
#include "Core/Engine.h"
#include "Engine/WindowSubsystem.h"

REGISTER_ENGINE_SUBSYSTEM(AudioSubsystem)

void AudioSubsystem::Initialize(SubsystemCollection& collection) {

    collection.InitializeDependency<WindowSubsystem>();
    // bus
    m_events = collection.InitializeDependency<EventSubsystem>();

    InitAudioDevice();
    //abonnement
    m_events->Subscribe(this);
}

void AudioSubsystem::Deinitialize() {
    //désabonnement
    m_events->Unsubscribe(this);

    CloseAudioDevice();
}

void AudioSubsystem::Play(SoundId id) {
    // évite la boucle
    AssetSubsystem* assets = GetEngine().GetSubsystem<AssetSubsystem>();
    PlaySound(assets->GetSound(id));
}

void AudioSubsystem::OnShotFired() {
    Play(SoundId::Laser);
}

void AudioSubsystem::OnAlienDestroyed() {
    Play(SoundId::AlienDeath);
}

void AudioSubsystem::OnFleetStep() {
    Play(SoundId::Step);
}

void AudioSubsystem::OnGameEnded(bool victory) {
    Play(victory ? SoundId::Win : SoundId::Lose);
}
