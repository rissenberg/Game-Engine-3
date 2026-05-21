#ifndef CAMERA_SYSTEM_H
#define CAMERA_SYSTEM_H

#include "../../Ecs/Systems/ISystem.h"
#include "../Components/GameSystemsContext.h"

class CameraSystem final : public ISystem
{
    GameSystemsContext& _context;

public:
    CameraSystem(World& world, GameSystemsContext& context);

    void OnInit() override;
    void OnUpdate() override;
};

#endif //CAMERA_SYSTEM_H
