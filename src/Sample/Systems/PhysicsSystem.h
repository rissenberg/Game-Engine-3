#ifndef PHYSICS_SYSTEM_H
#define PHYSICS_SYSTEM_H

#include "../../Ecs/Systems/ISystem.h"
#include "../Components/GameSystemsContext.h"

class PhysicsSystem final : public ISystem
{
    GameSystemsContext& _context;

public:
    PhysicsSystem(World& world, GameSystemsContext& context);

    void OnInit() override;
    void OnUpdate() override;
};

#endif //PHYSICS_SYSTEM_H
