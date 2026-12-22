#pragma once
#include "Core/Subsystem.h"

class SaveSubsystem : public EngineSubsystem {
public:
    const char* GetName() const override { return "SaveSubsystem"; }

    void Initialize(SubsystemCollection& collection) override;
    void Deinitialize() override;

    int GetBestScore() const { return m_bestScore; }

    void SubmitScore(int score);

private:
    int m_bestScore = 0;
};
