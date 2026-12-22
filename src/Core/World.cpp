#include "Core/World.h"

static const char* WorldTypeToString(WorldType type) {
    switch (type) {
        case WorldType::Menu: return "World(Menu)";
        case WorldType::Game: return "World(Game)";
    }
    return "World(?)";
}

World::World(Engine& engine, WorldType type) : m_engine(engine), m_type(type) {
    m_subsystems.InitializeAll(SubsystemLevel::World, this, WorldTypeToString(type));
}

World::~World() {
    m_subsystems.DeinitializeAll();
}

const char* World::GetName() const {
    return WorldTypeToString(m_type);
}

void World::Tick(float dt) {
    m_subsystems.TickAll(dt);
}

void World::Draw() {
    m_subsystems.DrawAll();
}
