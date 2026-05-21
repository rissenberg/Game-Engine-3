#include "PhysicsSystem.h"

#include <algorithm>
#include <vector>

#include "../../Game/Components.h"
#include "../Utils/GameWorldUtils.h"

PhysicsSystem::PhysicsSystem(World& world, GameSystemsContext& context)
    : ISystem(world),
      _context(context)
{
}

void PhysicsSystem::OnInit()
{
}

void PhysicsSystem::OnUpdate()
{
    auto& transforms = world.GetStorage<TransformComponent>();
    auto& velocities = world.GetStorage<VelocityComponent>();
    auto& players = world.GetStorage<PlayerTag>();
    auto& gravity = world.GetStorage<GravityComponent>();
    auto& tiles = world.GetStorage<TileTag>();
    auto& finishes = world.GetStorage<FinishTag>();
    auto& bricks = world.GetStorage<BrickTag>();

    const std::vector<int> solidTiles(tiles.Entities().begin(), tiles.Entities().end());
    std::vector<int> bricksToRemove;

    for (const int entity : players.Entities())
    {
        auto& transform = transforms.Get(entity);
        auto& velocity = velocities.Get(entity);
        auto& player = players.Get(entity);

        transform.PreviousPosition = transform.Position;
        velocity.Value.y += gravity.Get(entity).Value;
        velocity.Value.x = std::clamp(velocity.Value.x, -velocity.MaxSpeed, velocity.MaxSpeed);
        velocity.Value.y = std::clamp(velocity.Value.y, -velocity.MaxSpeed, velocity.MaxSpeed);
        player.OnGround = false;

        transform.Position.x += velocity.Value.x;
        for (const int tile : solidTiles)
        {
            if (!world.IsEntityAlive(tile))
                continue;

            const auto playerBounds = GameWorld::Bounds(world, entity);
            const auto tileBounds = GameWorld::Bounds(world, tile);
            const sf::FloatRect previousPlayerBounds(
                {transform.PreviousPosition.x - playerBounds.size.x / 2.f,
                    transform.PreviousPosition.y - playerBounds.size.y / 2.f},
                playerBounds.size);
            const bool wasVerticallyInside =
                previousPlayerBounds.position.y + previousPlayerBounds.size.y > tileBounds.position.y + 1.f &&
                previousPlayerBounds.position.y < tileBounds.position.y + tileBounds.size.y - 1.f;

            if (playerBounds.findIntersection(tileBounds).has_value() && wasVerticallyInside)
            {
                if (velocity.Value.x > 0.f)
                    transform.Position.x = tileBounds.position.x - playerBounds.size.x / 2.f;
                else if (velocity.Value.x < 0.f)
                    transform.Position.x = tileBounds.position.x + tileBounds.size.x + playerBounds.size.x / 2.f;
                velocity.Value.x = 0.f;
            }
        }

        transform.Position.y += velocity.Value.y;
        for (const int tile : solidTiles)
        {
            if (!world.IsEntityAlive(tile) || !GameWorld::Intersects(world, entity, tile))
                continue;

            if (velocity.Value.y > 0.f)
            {
                transform.Position.y = GameWorld::Bounds(world, tile).position.y -
                    GameWorld::Bounds(world, entity).size.y / 2.f;
                player.OnGround = true;
            }
            else if (velocity.Value.y < 0.f)
            {
                transform.Position.y = GameWorld::Bounds(world, tile).position.y +
                    GameWorld::Bounds(world, tile).size.y +
                    GameWorld::Bounds(world, entity).size.y / 2.f;
                if (bricks.Has(tile) && std::ranges::find(bricksToRemove, tile) == bricksToRemove.end())
                {
                    GameWorld::CreateExplosion(world, *_context.Assets, *_context.Config, transforms.Get(tile).Position);
                    bricksToRemove.push_back(tile);
                }
            }
            velocity.Value.y = 0.f;
        }

        for (const int finish : finishes.Entities())
        {
            if (GameWorld::Intersects(world, entity, finish))
            {
                if (_context.FinishLevel)
                    _context.FinishLevel();
                return;
            }
        }

        if (transform.Position.y > _context.WindowHeight + 160.f)
        {
            transform.Position = player.Spawn;
            velocity.Value = {};
        }
    }

    for (const int brick : bricksToRemove)
    {
        if (world.IsEntityAlive(brick))
            world.RemoveEntity(brick);
    }
}
