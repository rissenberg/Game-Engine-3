#include "Filter.h"

#include <limits>

size_t Filter::FindMinComponentStorage() const
{
    size_t result = 0;
    int minCount = std::numeric_limits<int>::max();
    for (size_t i = 0; i < _componentStorages.size(); ++i)
    {
        if (_componentStorages[i]->Count() < minCount)
        {
            minCount = _componentStorages[i]->Count();
            result = i;
        }
    }
    return result;
}

bool Filter::Iterator::HasAllComponents() const
{
    if (_current >= _minStorageEntities.size())
        return false;

    const int entity = _minStorageEntities[_current];
    if (!_world.IsEntityAlive(entity))
        return false;

    for (const auto& storage : _storages)
    {
        if (!storage->Has(entity))
            return false;
    }
    return true;
}

Filter::Iterator& Filter::Iterator::Increment()
{
    do
    {
        ++_current;
    }
    while (_current < _minStorageEntities.size() && !HasAllComponents());

    if (_current < _minStorageEntities.size())
        _currentEntity = _minStorageEntities[_current];
    return *this;
}

Filter::Iterator::value_type Filter::Iterator::operator*() const
{
    return _currentEntity;
}

Filter::Iterator& Filter::Iterator::operator++()
{
    return Increment();
}

bool Filter::Iterator::operator!=(const Iterator &other) const
{
    return _current != other._current || &_world != &other._world;
}

Filter::Filter(World& world, const std::vector<std::shared_ptr<BaseComponentStorage>>& componentStorages)
    : _world(world), _componentStorages(componentStorages)
{
}

Filter::Iterator::Iterator(World& world,
    const std::vector<std::shared_ptr<BaseComponentStorage>>& storages,
    const std::span<const int>& minStorageEntities, const size_t minStorageIndex,
    const size_t current)
    : _world(world),
      _minStorageEntities(minStorageEntities),
      _storages(storages),
      _minStorageIndex(minStorageIndex),
      _currentEntity(-1),
      _current(current)
{
    if (_current < _minStorageEntities.size())
    {
        if (!HasAllComponents())
            Increment();
        else
            _currentEntity = _minStorageEntities[_current];
    }
}

Filter::Iterator Filter::begin()
{
    if (_componentStorages.empty())
        return end();

    _minStorageIndex = FindMinComponentStorage();
    return Iterator(_world, _componentStorages, _componentStorages[_minStorageIndex]->Entities(),
        _minStorageIndex, 0);
}

Filter::Iterator Filter::end()
{
    if (_componentStorages.empty())
        return Iterator(_world, _componentStorages, {}, 0, 0);

    if (_minStorageIndex == static_cast<size_t>(-1))
        _minStorageIndex = FindMinComponentStorage();

    const auto entities = _componentStorages[_minStorageIndex]->Entities();
    return Iterator(_world, _componentStorages, entities, _minStorageIndex, entities.size());
}
