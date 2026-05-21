#ifndef PLAYER_INPUT_SYSTEM_H
#define PLAYER_INPUT_SYSTEM_H

#include "../../Ecs/Systems/ISystem.h"
#include "../Components/GameSystemsContext.h"

class PlayerInputSystem final : public ISystem
{
    GameSystemsContext& _context;

public:
    PlayerInputSystem(World& world, GameSystemsContext& context);

    void OnInit() override;
    void OnUpdate() override;
};

#endif //PLAYER_INPUT_SYSTEM_H
