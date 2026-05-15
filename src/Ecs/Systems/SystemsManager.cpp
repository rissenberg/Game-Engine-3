#include "SystemsManager.h"

SystemsManager::SystemsManager(World& world)
    : _world(world)
{
}

SystemsManager& SystemsManager::AddInitializer(std::shared_ptr<IInitializer> initializer)
{
    _newInitializers.push_back(initializer);
    return *this;
}

SystemsManager& SystemsManager::AddSystem(std::shared_ptr<ISystem> system)
{
    _systems.push_back(system);
    _newInitializers.push_back(system);
    return *this;
}

void SystemsManager::Initialize()
{
    for (const auto& initializer : _newInitializers)
    {
        initializer->OnInit();
        _initializers.push_back(initializer);
    }
    _newInitializers.clear();
}

void SystemsManager::Update()
{
    Initialize();
    for (const auto& system : _systems)
        system->OnUpdate();
}
