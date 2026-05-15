#ifndef GAME_COMPONENTS_H
#define GAME_COMPONENTS_H

#include <string>
#include <unordered_map>

#include <SFML/Graphics.hpp>

#include "../GameEngine/Assets/Animation.h"

struct TransformComponent
{
    sf::Vector2f Position {};
    sf::Vector2f PreviousPosition {};
    sf::Vector2f Scale {1.f, 1.f};
};

struct VelocityComponent
{
    sf::Vector2f Value {};
    float MoveSpeed = 0.f;
    float JumpSpeed = 0.f;
    float MaxSpeed = 0.f;
};

struct GravityComponent
{
    float Value = 0.f;
};

struct BoundingBoxComponent
{
    sf::Vector2f Size {};
};

struct CircleColliderComponent
{
    float Radius = 0.f;
};

struct SpriteComponent
{
    const sf::Texture* Texture = nullptr;
    sf::Vector2i Size {};
};

struct AnimatorComponent
{
    std::unordered_map<std::string, const Animation*> Animations;
};

struct AnimationStateComponent
{
    std::string Current;
    size_t Frame = 0;
    size_t Tick = 0;
    bool Loop = true;
    bool Finished = false;
    bool Playing = true;
};

struct PlayerTag
{
    sf::Vector2f Spawn {};
    int Facing = 1;
    bool OnGround = false;
    float ShootCooldown = 0.f;
    float ShootDelay = 0.35f;
    float ShootAnimationTimer = 0.f;
    float ShootAnimationTime = 0.18f;
};

struct TileTag {};
struct BrickTag {};
struct DecorTag {};
struct FinishTag {};
struct BulletTag
{
    int Direction = 1;
};
struct DestroyAfterAnimationTag {};
struct DefaultCameraTag {};
struct FollowXCameraTag
{
    int Target = -1;
};

#endif //GAME_COMPONENTS_H
