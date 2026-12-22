#pragma once
#include "Core/SubsystemCollection.h"

class Engine;

enum class WorldType {
    Menu,
    Game
};

struct Cannon {
    float x = 400.0f;
    float y = 500.0f;
    float speed = 250.0f;
    float width = 100.0f;
    float height = 50.0f;
    float fireCooldown = 0.0f;   
};


class World {
public:
    World(Engine& engine, WorldType type);
    ~World();

    void Tick(float dt);
    void Draw();

    Engine& GetEngine() const { return m_engine; }
    WorldType GetType() const { return m_type; }
    const char* GetName() const;
    Cannon& GetCannon() { return m_cannon; }

    bool IsGameOver() const { return m_gameOver; }
    void SetGameOver(bool gameOver) { m_gameOver = gameOver; }

    // log
    const SubsystemCollection& GetSubsystems() const { return m_subsystems; }

    template<typename T>
    T* GetSubsystem() const {
        return m_subsystems.GetSubsystem<T>();
    }

private:
    Engine& m_engine;
    WorldType m_type;
    Cannon m_cannon;
    bool m_gameOver = false;
    SubsystemCollection m_subsystems;
};
