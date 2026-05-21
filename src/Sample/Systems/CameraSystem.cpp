#include "CameraSystem.h"

#include <algorithm>

#include "../../Game/Components.h"

CameraSystem::CameraSystem(World& world, GameSystemsContext& context)
    : ISystem(world),
      _context(context)
{
}

void CameraSystem::OnInit()
{
}

void CameraSystem::OnUpdate()
{
    auto& cameras = world.GetStorage<FollowXCameraTag>();
    auto& transforms = world.GetStorage<TransformComponent>();
    for (const int camera : cameras.Entities())
    {
        const int target = cameras.Get(camera).Target;
        if (world.IsEntityAlive(target))
        {
            const float centerX = std::max(_context.WindowWidth / 2.f, transforms.Get(target).Position.x);
            _context.WorldView->setCenter({centerX, _context.WindowHeight / 2.f});
        }
    }
}
