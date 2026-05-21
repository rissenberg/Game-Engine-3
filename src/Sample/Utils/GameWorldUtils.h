#ifndef GAME_WORLD_UTILS_H
#define GAME_WORLD_UTILS_H

#include <SFML/Graphics/Rect.hpp>
#include <SFML/System/Vector2.hpp>
#include <nlohmann/json.hpp>

#include "../../Ecs/World/World.h"
#include "../../GameEngine/Assets/AssetManager.h"

namespace GameWorld
{
    sf::FloatRect Bounds(World& world, int entity);
    bool Intersects(World& world, int a, int b);
    float MoveTowards(float current, float target, float step);

    int CreateBullet(
        World& world,
        const AssetManager& assets,
        const nlohmann::json& config,
        sf::Vector2f position,
        int direction);

    int CreateExplosion(
        World& world,
        const AssetManager& assets,
        const nlohmann::json& config,
        sf::Vector2f position);
}

#endif //GAME_WORLD_UTILS_H
