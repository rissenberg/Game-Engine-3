#include "GameWorldUtils.h"

#include <algorithm>

#include "../../Game/AssetNames.h"
#include "../../Game/Components.h"

namespace GameWorld
{
    sf::FloatRect Bounds(World& world, const int entity)
    {
        const auto& transform = world.GetStorage<TransformComponent>().Get(entity);

        if (world.GetStorage<BoundingBoxComponent>().Has(entity))
        {
            const auto& box = world.GetStorage<BoundingBoxComponent>().Get(entity);
            return {{transform.Position.x - box.Size.x / 2.f, transform.Position.y - box.Size.y / 2.f}, box.Size};
        }

        const auto& circle = world.GetStorage<CircleColliderComponent>().Get(entity);
        return {{transform.Position.x - circle.Radius, transform.Position.y - circle.Radius},
            {circle.Radius * 2.f, circle.Radius * 2.f}};
    }

    bool Intersects(World& world, const int a, const int b)
    {
        return Bounds(world, a).findIntersection(Bounds(world, b)).has_value();
    }

    float MoveTowards(const float current, const float target, const float step)
    {
        if (current < target)
            return std::min(current + step, target);
        if (current > target)
            return std::max(current - step, target);
        return current;
    }

    int CreateBullet(
        World& world,
        const AssetManager& assets,
        const nlohmann::json& config,
        const sf::Vector2f position,
        const int direction)
    {
        const auto& bullet = config[Assets::Bullet];
        const auto& texture = assets.GetTexture(bullet["BaseTexture"].get<std::string>());
        const auto size = texture.getSize();
        const int entity = world.CreateEntity();

        world.GetStorage<TransformComponent>().Add(entity, TransformComponent {position, position});
        world.GetStorage<SpriteComponent>().Add(entity, SpriteComponent {
            &texture,
            sf::Vector2i(static_cast<int>(size.x), static_cast<int>(size.y))
        });
        world.GetStorage<BoundingBoxComponent>().Add(entity, BoundingBoxComponent {
            sf::Vector2f(static_cast<float>(size.x), static_cast<float>(size.y))
        });
        world.GetStorage<BulletTag>().Add(entity, BulletTag {direction});
        world.GetStorage<VelocityComponent>().Add(entity, VelocityComponent {
            {direction * bullet["SX"].get<float>(), 0.f},
            0.f,
            0.f,
            bullet["SX"].get<float>()
        });
        world.GetStorage<CircleColliderComponent>().Add(entity, CircleColliderComponent {
            bullet["Radius"].get<float>()
        });
        return entity;
    }

    int CreateExplosion(
        World& world,
        const AssetManager& assets,
        const nlohmann::json& config,
        const sf::Vector2f position)
    {
        const int entity = world.CreateEntity();
        const auto destroyAnimation = config[Objects::Brick]["DestroyAnimation"].get<std::string>();
        const auto& animation = assets.GetAnimation(destroyAnimation);

        world.GetStorage<TransformComponent>().Add(entity, TransformComponent {position, position});
        world.GetStorage<SpriteComponent>().Add(entity, SpriteComponent {&animation.GetTexture(), animation.Size()});

        AnimatorComponent animator;
        animator.Animations[destroyAnimation] = &animation;
        world.GetStorage<AnimatorComponent>().Add(entity, animator);
        world.GetStorage<AnimationStateComponent>().Add(entity, AnimationStateComponent {
            destroyAnimation, 0, 0, false, false, true
        });
        world.GetStorage<DestroyAfterAnimationTag>().Add(entity, DestroyAfterAnimationTag {});
        return entity;
    }
}
