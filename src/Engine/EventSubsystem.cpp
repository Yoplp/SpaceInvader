#include "Engine/EventSubsystem.h"
#include "Core/SubsystemCollection.h"
#include <iostream>

REGISTER_ENGINE_SUBSYSTEM(EventSubsystem)

void EventSubsystem::Subscribe(GameEventListener* listener) {
    if (m_count >= MAX_LISTENERS) return;   // tableau plein 
    m_listeners[m_count] = listener;
    m_count++;
    std::cout << "[Events] + abonnement (total : " << m_count << ")" << std::endl;
}

void EventSubsystem::Unsubscribe(GameEventListener* listener) {
    for (int i = 0; i < m_count; i++) {
        if (m_listeners[i] == listener) {
            // On décale tous 
            for (int j = i; j < m_count - 1; j++) {
                m_listeners[j] = m_listeners[j + 1];
            }
            m_count--;
            std::cout << "[Events] - desabonnement (total : " << m_count << ")" << std::endl;
            return;
        }
    }
}

void EventSubsystem::BroadcastShotFired() {
    for (int i = 0; i < m_count; i++) {
        m_listeners[i]->OnShotFired();
    }
}

void EventSubsystem::BroadcastAlienDestroyed() {
    for (int i = 0; i < m_count; i++) {
        m_listeners[i]->OnAlienDestroyed();
    }
}

void EventSubsystem::BroadcastFleetStep() {
    for (int i = 0; i < m_count; i++) {
        m_listeners[i]->OnFleetStep();
    }
}

void EventSubsystem::BroadcastGameEnded(bool victory) {
    for (int i = 0; i < m_count; i++) {
        m_listeners[i]->OnGameEnded(victory);
    }
}
