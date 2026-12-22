#pragma once
#include "Core/SubsystemCollection.h"

class Engine;


class LocalPlayer {
public:
    //initialisation dans l'engine
    LocalPlayer(Engine& engine);
    //déinitialisation
    ~LocalPlayer();

    //update
    void Tick(float dt);
    void Draw();

    Engine& GetEngine() const { return m_engine; }
    const SubsystemCollection& GetSubsystems() const { return m_subsystems; }

    template<typename T>
    T* GetSubsystem() const {
        return m_subsystems.GetSubsystem<T>();
    }

private:
    Engine& m_engine;
    SubsystemCollection m_subsystems;
};
