#include "World.h"

void World::EntityComponentsChanged(const int e, const int storageId, const bool added)
{
    if (!IsEntityAlive(e))
        return;
    if (added)
        _entities[e].AddComponent(storageId);
    else
        _entities[e].RemoveComponent(storageId);
}

World::World()
{
    _entities.reserve(DefaultEntitiesCapacity);
    _freeEntities.reserve(DefaultEntitiesCapacity);
}

int World::CreateEntity()
{
    if (!_freeEntities.empty())
    {
        const int e = _freeEntities.back();
        _freeEntities.pop_back();
        _entities[e].Recycle();
        return e;
    }

    const int e = static_cast<int>(_entities.size());
    _entities.emplace_back(e, 0);
    return e;
}

void World::RemoveEntity(int e)
{
    if (!IsEntityAlive(e))
        return;

    const auto components = _entities[e].Components();
    for (const int componentId : components)
    {
        for (const auto& storage : _componentStorages)
        {
            if (storage->Id() == componentId)
            {
                storage->Remove(e);
                break;
            }
        }
    }

    _entities[e].Remove();
    _freeEntities.push_back(e);
}

EntityId World::GetPackedEntity(const int e) const
{
    if (!IsEntityAlive(e))
        return InvalidEntity;
    return _entities[e];
}

std::vector<int> World::AliveEntities() const
{
    std::vector<int> result;
    result.reserve(_entities.size());
    for (int e = 0; e < static_cast<int>(_entities.size()); ++e)
    {
        if (IsEntityAlive(e))
            result.push_back(e);
    }
    return result;
}

bool World::UnpackEntity(const EntityId &eId, int &e) const
{
    if (eId.Id < 0 || eId.Id >= static_cast<int>(_entities.size()))
        return false;
    if (_entities[eId.Id] != eId || _entities[eId.Id].IsRemoved())
        return false;
    e = eId.Id;
    return true;
}

bool World::IsEntityAlive(const int e) const
{
    return e >= 0 && e < static_cast<int>(_entities.size()) && !_entities[e].IsRemoved();
}
