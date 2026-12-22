#include "Engine/AssetSubsystem.h"
#include "Core/SubsystemCollection.h"
#include "Engine/AudioSubsystem.h"

REGISTER_ENGINE_SUBSYSTEM(AssetSubsystem)

// Chemin de chaque fichier
static const char* const SOUND_FILES[] = {
    "assets/laser.wav",
    "assets/alienDeath.wav",
    "assets/step.wav",
    "assets/win.wav",
    "assets/lose.wav",
};

void AssetSubsystem::Initialize(SubsystemCollection& collection) {
    // demande audio avant 
    collection.InitializeDependency<AudioSubsystem>();

    //charge les sons
    for (int i = 0; i < 5; i++) {
        // GetApplicationDirectory() = dossier de l'exe 
        m_sounds[i] = LoadSound(TextFormat("%s%s", GetApplicationDirectory(), SOUND_FILES[i]));
    }
}

//décharge les sons
void AssetSubsystem::Deinitialize() {
    for (int i = 0; i < 5; i++) {
        UnloadSound(m_sounds[i]);
    }
}

// avoir le son
const Sound& AssetSubsystem::GetSound(SoundId id) const {
    return m_sounds[static_cast<int>(id)];
}
