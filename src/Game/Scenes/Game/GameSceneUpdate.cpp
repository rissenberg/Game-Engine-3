#include "GameScene.h"

#include <algorithm>
#include <cmath>
#include <fstream>
#include <vector>

#include "../../../GameEngine/GameEngine.h"
#include "../../AssetNames.h"
#include "../Menu/MenuScene.h"

float MoveTowards(const float current, const float target, const float step)
{
    if (current < target)
        return std::min(current + step, target);
    if (current > target)
        return std::max(current - step, target);
    return current;
}

void GameScene::Update(const float delta)
{
    const bool backPressed = actionMap[Actions::Back]->Type() == Start;
    const bool pausePressed = actionMap[Actions::TogglePause]->Type() == Start;

    if (backPressed && !_backWasPressed)
    {
        gameEngine.LoadScene<MenuScene>(gameEngine);
        return;
    }

    if (pausePressed && !_pauseWasPressed)
        _paused = !_paused;

    _backWasPressed = backPressed;
    _pauseWasPressed = pausePressed;

    if (!_paused)
    {
        _elapsedTime += delta;
        HandleInput(delta);
        UpdatePhysics();
        UpdateBullets();
        UpdateAnimations();
        UpdateCamera();
    }
}

void GameScene::HandleInput(const float delta)
{
    auto& players = world.GetStorage<PlayerTag>();
    auto& transforms = world.GetStorage<TransformComponent>();
    auto& velocities = world.GetStorage<VelocityComponent>();
    auto& animationStates = world.GetStorage<AnimationStateComponent>();

    for (const int entity : players.Entities())
    {
        auto& player = players.Get(entity);
        auto& velocity = velocities.Get(entity);
        auto& animation = animationStates.Get(entity);

        player.ShootCooldown = std::max(0.f, player.ShootCooldown - delta);
        player.ShootAnimationTimer = std::max(0.f, player.ShootAnimationTimer - delta);

        const bool moveLeft = actionMap[Actions::MoveLeft]->Type() == Start;
        const bool moveRight = actionMap[Actions::MoveRight]->Type() == Start;

        if (moveLeft && !moveRight)
        {
            velocity.Value.x = MoveTowards(velocity.Value.x, -velocity.MoveSpeed, HorizontalAcceleration);
            player.Facing = -1;
        }
        else if (moveRight && !moveLeft)
        {
            velocity.Value.x = MoveTowards(velocity.Value.x, velocity.MoveSpeed, HorizontalAcceleration);
            player.Facing = 1;
        }
        else
        {
            const float friction = player.OnGround ? GroundFriction : AirFriction;
            velocity.Value.x = MoveTowards(velocity.Value.x, 0.f, friction);
        }

        if (actionMap[Actions::Jump]->Type() == Start && player.OnGround)
        {
            velocity.Value.y = -velocity.JumpSpeed;
            player.OnGround = false;
        }
        if (actionMap[Actions::Shoot]->Type() == Start && player.ShootCooldown <= 0.f)
        {
            const auto pos = transforms.Get(entity).Position + sf::Vector2f(player.Facing * 36.f, -8.f);
            CreateBullet(pos, player.Facing);
            player.ShootCooldown = player.ShootDelay;
            if (player.OnGround)
                player.ShootAnimationTimer = player.ShootAnimationTime;
        }

        const auto& playerConfig = _config[Objects::Player];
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

void GameScene::UpdatePhysics()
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

            const auto playerBounds = Bounds(entity);
            const auto tileBounds = Bounds(tile);
            const sf::FloatRect previousPlayerBounds(
                {transform.PreviousPosition.x - playerBounds.size.x / 2.f,
                    transform.PreviousPosition.y - playerBounds.size.y / 2.f},
                playerBounds.size);
            const auto intersection = playerBounds.findIntersection(tileBounds);
            const bool wasVerticallyInside =
                previousPlayerBounds.position.y + previousPlayerBounds.size.y > tileBounds.position.y + 1.f &&
                previousPlayerBounds.position.y < tileBounds.position.y + tileBounds.size.y - 1.f;

            if (intersection.has_value() && wasVerticallyInside)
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
            if (!world.IsEntityAlive(tile))
                continue;

            if (!Intersects(entity, tile))
                continue;

            if (velocity.Value.y > 0.f)
            {
                transform.Position.y = Bounds(tile).position.y - Bounds(entity).size.y / 2.f;
                player.OnGround = true;
            }
            else if (velocity.Value.y < 0.f)
            {
                transform.Position.y = Bounds(tile).position.y + Bounds(tile).size.y + Bounds(entity).size.y / 2.f;
                if (bricks.Has(tile) && std::ranges::find(bricksToRemove, tile) == bricksToRemove.end())
                {
                    CreateExplosion(transforms.Get(tile).Position);
                    bricksToRemove.push_back(tile);
                }
            }
            velocity.Value.y = 0.f;
        }

        for (const int finish : finishes.Entities())
        {
            if (Intersects(entity, finish))
            {
                SaveBestTime();
                gameEngine.LoadScene<MenuScene>(gameEngine);
                return;
            }
        }

        if (transform.Position.y > WindowHeight + 160.f)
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

void GameScene::UpdateBullets()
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

        if (transform.Position.x < _worldView.getCenter().x - WindowWidth ||
            transform.Position.x > _worldView.getCenter().x + WindowWidth)
        {
            remove.push_back(bullet);
            continue;
        }

        for (const int brick : bricks.Entities())
        {
            if (Intersects(bullet, brick))
            {
                CreateExplosion(transforms.Get(brick).Position);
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

void GameScene::UpdateAnimations()
{
    auto& states = world.GetStorage<AnimationStateComponent>();
    auto& animators = world.GetStorage<AnimatorComponent>();
    auto& sprites = world.GetStorage<SpriteComponent>();
    auto& destroyAfterAnimation = world.GetStorage<DestroyAfterAnimationTag>();

    std::vector<int> entitiesToRemove;
    for (const int entity : states.Entities())
    {
        auto& state = states.Get(entity);
        if (state.Finished)
        {
            if (destroyAfterAnimation.Has(entity))
                entitiesToRemove.push_back(entity);
            continue;
        }

        auto& animator = animators.Get(entity);
        const auto animationIt = animator.Animations.find(state.Current);
        if (animationIt == animator.Animations.end())
            continue;

        const auto& animation = *animationIt->second;
        sprites.Get(entity).Texture = &animation.GetTexture();
        sprites.Get(entity).Size = animation.Size();

        if (!state.Playing)
            continue;

        if (++state.Tick >= animation.FrameDuration())
        {
            state.Tick = 0;
            ++state.Frame;
            if (state.Frame >= animation.FrameCount())
            {
                if (state.Loop)
                    state.Frame = 0;
                else
                {
                    state.Frame = animation.FrameCount() - 1;
                    state.Finished = true;
                }
            }
        }
    }

    for (const int entity : entitiesToRemove)
    {
        if (world.IsEntityAlive(entity))
            world.RemoveEntity(entity);
    }
}

void GameScene::UpdateCamera()
{
    auto& cameras = world.GetStorage<FollowXCameraTag>();
    auto& transforms = world.GetStorage<TransformComponent>();
    for (const int camera : cameras.Entities())
    {
        const int target = cameras.Get(camera).Target;
        if (world.IsEntityAlive(target))
        {
            const float centerX = std::max(WindowWidth / 2.f, transforms.Get(target).Position.x);
            _worldView.setCenter({centerX, WindowHeight / 2.f});
        }
    }
}

sf::FloatRect GameScene::Bounds(const int entity) const
{
    auto& mutableWorld = const_cast<World&>(world);
    const auto& transform = mutableWorld.GetStorage<TransformComponent>().Get(entity);

    if (mutableWorld.GetStorage<BoundingBoxComponent>().Has(entity))
    {
        const auto& box = mutableWorld.GetStorage<BoundingBoxComponent>().Get(entity);
        return {{transform.Position.x - box.Size.x / 2.f, transform.Position.y - box.Size.y / 2.f}, box.Size};
    }

    const auto& circle = mutableWorld.GetStorage<CircleColliderComponent>().Get(entity);
    return {{transform.Position.x - circle.Radius, transform.Position.y - circle.Radius},
        {circle.Radius * 2.f, circle.Radius * 2.f}};
}

bool GameScene::Intersects(const int a, const int b) const
{
    return Bounds(a).findIntersection(Bounds(b)).has_value();
}

void GameScene::SaveBestTime() const
{
    float best = 0.f;
    {
        std::ifstream file("best_time.txt");
        file >> best;
    }

    if (best <= 0.f || _elapsedTime < best)
    {
        std::ofstream file("best_time.txt");
        file << _elapsedTime;
    }
}
