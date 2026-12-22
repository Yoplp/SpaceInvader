#pragma once
#include "Core/Subsystem.h"

// évenements écoutables
class GameEventListener {
public:
    // destructeur
    virtual ~GameEventListener() = default;

    virtual void OnShotFired() {}
    virtual void OnAlienDestroyed() {}
    virtual void OnFleetStep() {}
    virtual void OnGameEnded(bool victory) {}
};

// Bus d'événements à distibuer
class EventSubsystem : public EngineSubsystem {
public:
    static const int MAX_LISTENERS = 20;

    const char* GetName() const override { return "EventSubsystem"; }

    void Subscribe(GameEventListener* listener);
    void Unsubscribe(GameEventListener* listener);

    // Diffuse l'évenement
    void BroadcastShotFired();
    void BroadcastAlienDestroyed();
    void BroadcastFleetStep();
    void BroadcastGameEnded(bool victory);

private:
    GameEventListener* m_listeners[MAX_LISTENERS] = {};
    int m_count = 0;
};
