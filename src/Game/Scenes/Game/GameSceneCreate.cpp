#include "GameScene.h"

#include "../../../GameEngine/GameEngine.h"
#include "../../AssetNames.h"

int GameScene::CreateTexturedEntity(const std::string& textureName, const sf::Vector2f position, const bool centered)
{
    const int entity = world.CreateEntity();
    const auto& texture = gameEngine.Assets().GetTexture(textureName);
    const auto size = texture.getSize();

    world.GetStorage<TransformComponent>().Add(entity, TransformComponent {position, position});
    world.GetStorage<SpriteComponent>().Add(entity, SpriteComponent {
        &texture,
        sf::Vector2i(static_cast<int>(size.x), static_cast<int>(size.y))
    });
    if (centered)
        world.GetStorage<BoundingBoxComponent>().Add(entity, BoundingBoxComponent {
            sf::Vector2f(static_cast<float>(size.x), static_cast<float>(size.y))
        });
    return entity;
}

int GameScene::CreatePlayer(const sf::Vector2f position)
{
    const int entity = world.CreateEntity();
    const auto& player = _config[Objects::Player];
    const auto basePose = player["BasePose"].get<std::string>();
    const auto& baseAnimation = gameEngine.Assets().GetAnimation(basePose);

    world.GetStorage<TransformComponent>().Add(entity, TransformComponent {position, position});
    world.GetStorage<SpriteComponent>().Add(entity, SpriteComponent {&baseAnimation.GetTexture(), baseAnimation.Size()});
    world.GetStorage<VelocityComponent>().Add(entity, VelocityComponent {
        {},
        player["SX"].get<float>(),
        player["JY"].get<float>(),
        player["SM"].get<float>()
    });
    world.GetStorage<GravityComponent>().Add(entity, GravityComponent {player["GY"].get<float>()});
    world.GetStorage<BoundingBoxComponent>().Add(entity, BoundingBoxComponent {
        {player["Bbox"][0].get<float>(), player["Bbox"][1].get<float>()}
    });
    world.GetStorage<PlayerTag>().Add(entity, PlayerTag {
        position,
        1,
        false,
        0.f,
        player.value("ShootCooldown", 0.35f),
        0.f,
        player.value("ShootAnimationTime", 0.18f)
    });

    AnimatorComponent animator;
    for (const auto& animationName : player["Animations"])
    {
        const auto name = animationName.get<std::string>();
        animator.Animations[name] = &gameEngine.Assets().GetAnimation(name);
    }
    world.GetStorage<AnimatorComponent>().Add(entity, animator);
    world.GetStorage<AnimationStateComponent>().Add(entity, AnimationStateComponent {
        basePose, 0, 0, true, false, false
    });

    const int camera = world.CreateEntity();
    world.GetStorage<DefaultCameraTag>().Add(camera, DefaultCameraTag {});
    world.GetStorage<FollowXCameraTag>().Add(camera, FollowXCameraTag {entity});
    return entity;
}

int GameScene::CreateTile(const std::string& textureName, const sf::Vector2f position, const bool brick)
{
    const int entity = CreateTexturedEntity(textureName, position, true);
    world.GetStorage<TileTag>().Add(entity, TileTag {});
    if (brick)
        world.GetStorage<BrickTag>().Add(entity, BrickTag {});
    return entity;
}

int GameScene::CreateFinish(const sf::Vector2f position)
{
    const int entity = CreateTexturedEntity(Assets::Finish, position, true);
    world.GetStorage<FinishTag>().Add(entity, FinishTag {});
    return entity;
}

int GameScene::CreateBullet(const sf::Vector2f position, const int direction)
{
    const auto& bullet = _config[Assets::Bullet];
    const int entity = CreateTexturedEntity(bullet["BaseTexture"].get<std::string>(), position, true);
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

int GameScene::CreateExplosion(const sf::Vector2f position)
{
    const int entity = world.CreateEntity();
    const auto destroyAnimation = _config[Objects::Brick]["DestroyAnimation"].get<std::string>();
    const auto& animation = gameEngine.Assets().GetAnimation(destroyAnimation);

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
