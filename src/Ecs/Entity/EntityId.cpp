#include "EntityId.h"

#include <algorithm>

EntityId::EntityId(const int id, const int gen)
    : _gen(gen), Id(id)
{
}

void EntityId::AddComponent(const int component)
{
    if (std::ranges::find(_components, component) == _components.end())
        _components.push_back(component);
}

int EntityId::RemoveComponent(const int component)
{
    const auto it = std::ranges::find(_components, component);
    if (it == _components.end())
        return -1;

    const int index = static_cast<int>(std::distance(_components.begin(), it));
    *it = _components.back();
    _components.pop_back();
    return index;
}

bool EntityId::IsRemoved() const
{
    return _gen < 0;
}

const std::vector<int>& EntityId::Components() const
{
    return _components;
}

int EntityId::Gen() const
{
    return _gen;
}

void EntityId::Remove()
{
    if (_gen >= 0)
        _gen = -_gen - 1;
    _components.clear();
}

void EntityId::Recycle()
{
    _gen = -_gen + 1;
}

bool EntityId::Equals(const EntityId &other) const
{
    return Id == other.Id && _gen == other._gen;
}

bool EntityId::operator==(const EntityId &other) const
{
    return this->Equals(other);
}

bool EntityId::operator!=(const EntityId &other) const
{
    return !this->Equals(other);
}

std::ostream& operator<<(std::ostream &os, const EntityId &eId)
{
    os << "EntityId(id=" << eId.Id << ", gen=" << eId._gen << ")";
    return os;
}
