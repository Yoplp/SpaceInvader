#pragma once
#include "Core/Subsystem.h"
#include <vector>
#include <memory>
#include <typeindex>
#include <unordered_map>
#include <functional>
#include <iostream>

// définit la fabrique du sous système
using SubsystemFactory = std::function<std::unique_ptr<Subsystem>()>;

struct RegisteredSubsystemInfo {
    std::type_index typeIndex;
    SubsystemFactory factory;
};

// liste des subsystem
class SubsystemRegistry {
public:
    static void Register(SubsystemLevel level, std::type_index type, SubsystemFactory factory) {
        GetEntries(level).push_back({ type, std::move(factory) });
    }

    static const std::vector<RegisteredSubsystemInfo>& GetRegistered(SubsystemLevel level) {
        return GetEntries(level);
    }

private:
    static std::vector<RegisteredSubsystemInfo>& GetEntries(SubsystemLevel level) {
        static std::vector<RegisteredSubsystemInfo> s_engineEntries;
        static std::vector<RegisteredSubsystemInfo> s_playerEntries;
        static std::vector<RegisteredSubsystemInfo> s_worldEntries;

        switch (level) {
            case SubsystemLevel::Engine:      return s_engineEntries;
            case SubsystemLevel::LocalPlayer: return s_playerEntries;
            case SubsystemLevel::World:       return s_worldEntries;
        }
        return s_engineEntries;
    }
};

// Le Conteneur possédé par Engine, World et LocalPlayer
class SubsystemCollection {
public:
    // Crée et initialise tous les sous-systèmes 
    void InitializeAll(SubsystemLevel level, void* outer, const char* outerName) {
        m_level = level;
        m_outer = outer;
        m_outerName = outerName;

        const auto& registered = SubsystemRegistry::GetRegistered(level);

        // Instanciation 
        for (const auto& info : registered) {
            auto instance = info.factory(); // fabrique l'objet
            instance->SetOuter(outer); // donne  propriétaire

            if (instance->ShouldCreateSubsystem(outer)) {
                m_subsystems[info.typeIndex] = std::move(instance); // on le range si il shouldcreate
            }
        }

        // Initialisation ceux créé
        for (const auto& info : registered) {
            auto it = m_subsystems.find(info.typeIndex);
            if (it != m_subsystems.end()) {
                InitializeSubsystem(info.typeIndex, it->second.get());
            }
        }
    }

    // dépendance 
    template<typename T>
    T* InitializeDependency() {
        std::type_index typeIdx(typeid(T));
        auto it = m_subsystems.find(typeIdx);
        if (it != m_subsystems.end()) {
            InitializeSubsystem(typeIdx, it->second.get());
            return static_cast<T*>(it->second.get());
        }
        return nullptr;
    }

    // getsubsystem avec le type
    template<typename T>
    T* GetSubsystem() const {
        auto it = m_subsystems.find(std::type_index(typeid(T)));
        if (it != m_subsystems.end()) {
            return static_cast<T*>(it->second.get());
        }
        return nullptr;
    }

    // deinisialisation inverse au début
    void DeinitializeAll() {
        // Parcours à l'envers 
        for (auto it = m_initializedOrder.rbegin(); it != m_initializedOrder.rend(); ++it) {
            Subsystem* sub = *it;
            
            sub->Deinitialize(); 
            
            // Log )
            std::cout << "[Deinit] [" << LevelToString(m_level) << "] "
                      << sub->GetName() << " (Owner: " << m_outerName << ")" << std::endl;
        }
        m_initializedOrder.clear();
        m_subsystems.clear();
    }

    //  Tick et  Draw 
    void TickAll(float dt) {
        for (Subsystem* sub : m_initializedOrder) {
            sub->Tick(dt);
        }
    }

    void DrawAll() {
        for (Subsystem* sub : m_initializedOrder) {
            sub->Draw();
        }
    }

    // avoir l'ordre d'initialisation
    const std::vector<Subsystem*>& GetInitializedSubsystems() const {
        return m_initializedOrder;
    }

private:
    void InitializeSubsystem(std::type_index typeIdx, Subsystem* sub) {
        //verif si deja init
        for (Subsystem* alreadyInit : m_initializedOrder) {
            if (alreadyInit == sub) return;
        }

        sub->Initialize(*this);

        // On l'ajoute à la liste des sous-systèmes initialisés 
        m_initializedOrder.push_back(sub);

        // Log 
        std::cout << "[Init]   [" << LevelToString(m_level) << "] "
                  << sub->GetName() << " (Owner: " << m_outerName << ")" << std::endl;
    }

    static const char* LevelToString(SubsystemLevel level) {
        switch (level) {
            case SubsystemLevel::Engine:      return "Engine";
            case SubsystemLevel::LocalPlayer: return "LocalPlayer";
            case SubsystemLevel::World:       return "World";
        }
        return "Unknown";
    }

    SubsystemLevel m_level = SubsystemLevel::Engine;
    void* m_outer = nullptr;
    const char* m_outerName = "";

    // Stockage propriétaire des instances
    std::unordered_map<std::type_index, std::unique_ptr<Subsystem>> m_subsystems;
    // Ordre exact dans lequel les sous-systèmes ont terminé leur Initialize()
    std::vector<Subsystem*> m_initializedOrder;
};

// enregistrement auto
#define REGISTER_SUBSYSTEM_INTERNAL(ClassName, Level) \
    namespace { \
        struct AutoRegister_##ClassName { \
            AutoRegister_##ClassName() { \
                SubsystemRegistry::Register( \
                    Level, \
                    std::type_index(typeid(ClassName)), \
                    []() -> std::unique_ptr<Subsystem> { return std::make_unique<ClassName>(); } \
                ); \
            } \
        }; \
        static AutoRegister_##ClassName s_autoRegister_##ClassName; \
    }

#define REGISTER_ENGINE_SUBSYSTEM(ClassName)       REGISTER_SUBSYSTEM_INTERNAL(ClassName, SubsystemLevel::Engine)
#define REGISTER_LOCAL_PLAYER_SUBSYSTEM(ClassName) REGISTER_SUBSYSTEM_INTERNAL(ClassName, SubsystemLevel::LocalPlayer)
#define REGISTER_WORLD_SUBSYSTEM(ClassName)        REGISTER_SUBSYSTEM_INTERNAL(ClassName, SubsystemLevel::World)