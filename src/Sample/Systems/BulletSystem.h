#ifndef BULLET_SYSTEM_H
#define BULLET_SYSTEM_H

#include "../../Ecs/Systems/ISystem.h"
#include "../Components/GameSystemsContext.h"

class BulletSystem final : public ISystem
{
    GameSystemsContext& _context;

public:
    BulletSystem(World& world, GameSystemsContext& context);

    void OnInit() override;
    void OnUpdate() override;
};

#endif //BULLET_SYSTEM_H
