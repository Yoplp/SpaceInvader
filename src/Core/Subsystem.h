#pragma once

class SubsystemCollection;
class Engine;
class World;
class LocalPlayer;


enum class SubsystemLevel {
    Engine,
    LocalPlayer,
    World
};

class Subsystem {
public:
    virtual ~Subsystem() = default;

    virtual bool ShouldCreateSubsystem(const void* outer) const { return true; }

    // Cycle de vie
    virtual void Initialize(SubsystemCollection& collection) {}
    virtual void Deinitialize() {}

    //actualisation
    virtual void Tick(float dt) {}
    virtual void Draw() {}

    // Identité du sous-système
    virtual const char* GetName() const = 0;

    virtual void SetOuter(void* outer) = 0;

    
};


class EngineSubsystem : public Subsystem {
public:
    void SetOuter(void* outer) override {
        m_engine = static_cast<Engine*>(outer);
    }

    Engine& GetEngine() const { return *m_engine; }

private:
    Engine* m_engine = nullptr;
};



class WorldSubsystem : public Subsystem {
public:
    void SetOuter(void* outer) override {
        m_world = static_cast<World*>(outer);
    }

    World& GetWorld() const { return *m_world; }

private:
    World* m_world = nullptr;
};


class LocalPlayerSubsystem : public Subsystem {
public:
    void SetOuter(void* outer) override {
        m_localplayer = static_cast<LocalPlayer*>(outer);
    }

    LocalPlayer& GetLocalPlayer() const { return *m_localplayer; }

private:
    LocalPlayer* m_localplayer = nullptr;
};