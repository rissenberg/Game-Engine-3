#include "GameScene.h"

#include <algorithm>
#include <fstream>
#include <stdexcept>

#include "../../../GameEngine/PathUtils.h"
#include "../../AssetNames.h"

using json = nlohmann::json;

void GameScene::LoadConfig()
{
    std::ifstream file(PathUtils::ResolveDataPath("game_config.json"));
    if (!file.is_open())
        throw std::runtime_error("Cannot open game_config.json");
    file >> _config;
}

sf::Vector2f GameScene::GridToWorld(const int x, const int y) const
{
    return {x * TileSize + TileSize / 2.f, WindowHeight - (y * TileSize + TileSize / 2.f)};
}

void GameScene::LoadLevel()
{
    std::ifstream file(PathUtils::ResolveDataPath("level.json"));
    if (!file.is_open())
        throw std::runtime_error("Cannot open level.json");

    json level;
    file >> level;

    for (const auto& object : level)
    {
        const auto name = object.at("name").get<std::string>();
        const auto position = GridToWorld(object.at("x").get<int>(), object.at("y").get<int>());

        if (name == Objects::Player)
            CreatePlayer(position);
        else if (name == Objects::Brick)
            CreateTile(_config[Objects::Brick]["BaseTexture"].get<std::string>(), position, true);
        else if (name == Objects::Finish)
            CreateFinish(position);
        else
        {
            const auto& tiles = _config["Tiles"];
            const auto tile = std::ranges::find_if(tiles, [&](const json& tileConfig)
            {
                return tileConfig.at("Name").get<std::string>() == name;
            });
            if (tile != tiles.end())
            {
                CreateTile(tile->at("BaseTexture").get<std::string>(), position);
                continue;
            }

            const auto& decorations = _config["Decorations"];
            const auto found = std::ranges::find_if(decorations, [&](const json& decor)
            {
                return decor.at("Name").get<std::string>() == name;
            });
            if (found != decorations.end())
            {
                const int entity = CreateTexturedEntity(found->at("BaseTexture").get<std::string>(), position, true);
                world.GetStorage<DecorTag>().Add(entity, DecorTag {});
            }
        }
    }
}
