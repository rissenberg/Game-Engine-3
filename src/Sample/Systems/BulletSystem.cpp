#include "BulletSystem.h"

#include <vector>

#include "../../Game/Components.h"
#include "../Utils/GameWorldUtils.h"

BulletSystem::BulletSystem(World& world, GameSystemsContext& context)
    : ISystem(world),
      _context(context)
{
}

void BulletSystem::OnInit()
{
}

void BulletSystem::OnUpdate()
{
    auto& transforms = world.GetStorage<TransformComponent>();
    auto& velocities = world.GetStorage<VelocityComponent>();
    auto& bullets = world.GetStorage<BulletTag>();
    auto& bricks = world.GetStorage<BrickTag>();

    std::vector<int> remove;
    for (const int bullet : bullets.Entities())
    {
        auto& transform = transforms.Get(bullet);
        transform.PreviousPosition = transform.Position;
        transform.Position += velocities.Get(bullet).Value;

        if (transform.Position.x < _context.WorldView->getCenter().x - _context.WindowWidth ||
            transform.Position.x > _context.WorldView->getCenter().x + _context.WindowWidth)
        {
            remove.push_back(bullet);
            continue;
        }

        for (const int brick : bricks.Entities())
        {
            if (GameWorld::Intersects(world, bullet, brick))
            {
                GameWorld::CreateExplosion(world, *_context.Assets, *_context.Config, transforms.Get(brick).Position);
                remove.push_back(bullet);
                remove.push_back(brick);
                break;
            }
        }
    }

    for (const int entity : remove)
    {
        if (world.IsEntityAlive(entity))
            world.RemoveEntity(entity);
    }
}
