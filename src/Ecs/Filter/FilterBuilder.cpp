#include "FilterBuilder.h"

FilterBuilder::FilterBuilder(World& world)
    : _world(world)
{
}

Filter FilterBuilder::Build() const
{
    return Filter(_world, _componentStorages);
}
