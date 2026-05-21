#include "PlayerInputSystem.h"

#include <algorithm>
#include <cmath>

#include "../../Game/AssetNames.h"
#include "../../Game/Components.h"
#include "../Utils/GameWorldUtils.h"

PlayerInputSystem::PlayerInputSystem(World& world, GameSystemsContext& context)
    : ISystem(world),
      _context(context)
{
}

void PlayerInputSystem::OnInit()
{
}

void PlayerInputSystem::OnUpdate()
{
    auto& players = world.GetStorage<PlayerTag>();
    auto& transforms = world.GetStorage<TransformComponent>();
    auto& velocities = world.GetStorage<VelocityComponent>();
    auto& animationStates = world.GetStorage<AnimationStateComponent>();
    auto& actions = *_context.Actions;
    const auto& config = *_context.Config;

    for (const int entity : players.Entities())
    {
        auto& player = players.Get(entity);
        auto& velocity = velocities.Get(entity);
        auto& animation = animationStates.Get(entity);

        player.ShootCooldown = std::max(0.f, player.ShootCooldown - _context.Delta);
        player.ShootAnimationTimer = std::max(0.f, player.ShootAnimationTimer - _context.Delta);

        const bool moveLeft = actions[Actions::MoveLeft]->Type() == Start;
        const bool moveRight = actions[Actions::MoveRight]->Type() == Start;

        if (moveLeft && !moveRight)
        {
            velocity.Value.x = GameWorld::MoveTowards(
                velocity.Value.x,
                -velocity.MoveSpeed,
                _context.HorizontalAcceleration);
            player.Facing = -1;
        }
        else if (moveRight && !moveLeft)
        {
            velocity.Value.x = GameWorld::MoveTowards(
                velocity.Value.x,
                velocity.MoveSpeed,
                _context.HorizontalAcceleration);
            player.Facing = 1;
        }
        else
        {
            const float friction = player.OnGround ? _context.GroundFriction : _context.AirFriction;
            velocity.Value.x = GameWorld::MoveTowards(velocity.Value.x, 0.f, friction);
        }

        if (actions[Actions::Jump]->Type() == Start && player.OnGround)
        {
            velocity.Value.y = -velocity.JumpSpeed;
            player.OnGround = false;
        }

        if (actions[Actions::Shoot]->Type() == Start && player.ShootCooldown <= 0.f)
        {
            const auto pos = transforms.Get(entity).Position + sf::Vector2f(player.Facing * 36.f, -8.f);
            GameWorld::CreateBullet(world, *_context.Assets, config, pos, player.Facing);
            player.ShootCooldown = player.ShootDelay;
            if (player.OnGround)
                player.ShootAnimationTimer = player.ShootAnimationTime;
        }

        const auto& playerConfig = config[Objects::Player];
        std::string nextAnimation = playerConfig["BasePose"].get<std::string>();
        bool shouldPlay = true;
        if (!player.OnGround)
        {
            nextAnimation = playerConfig.value("JumpPose", nextAnimation);
            shouldPlay = false;
        }
        else if (std::abs(velocity.Value.x) > 0.01f)
        {
            nextAnimation = playerConfig.value("RunPose", nextAnimation);
        }

        if (player.OnGround && player.ShootAnimationTimer > 0.f)
        {
            if (std::abs(velocity.Value.x) > 0.01f)
                nextAnimation = playerConfig.value("ShootRunPose", nextAnimation);
            else
            {
                nextAnimation = playerConfig.value("ShootIdlePose", nextAnimation);
                shouldPlay = false;
            }
        }

        if (animation.Current != nextAnimation)
        {
            animation.Current = nextAnimation;
            animation.Frame = 0;
            animation.Tick = 0;
            animation.Finished = false;
        }
        animation.Playing = shouldPlay;
    }
}
