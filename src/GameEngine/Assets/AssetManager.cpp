#include "AssetManager.h"

#include <fstream>
#include <iostream>
#include <stdexcept>

#include <nlohmann/json.hpp>

#include "../PathUtils.h"

using json = nlohmann::json;

void AssetManager::LoadFromFile(const std::string &path)
{
    const auto resolvedPath = PathUtils::ResolveDataPath(path);
    std::ifstream file(resolvedPath);
    if (!file.is_open())
        throw std::runtime_error("Cannot open assets file: " + path);

    json data;
    file >> data;

    for (const auto& texture : data.value("Textures", json::array()))
        AddTexture(texture.at("name").get<std::string>(), texture.at("path").get<std::string>());

    for (const auto& animation : data.value("Animations", json::array()))
    {
        AddAnimation(animation.at("name").get<std::string>(),
            animation.at("textureName").get<std::string>(),
            animation.at("frameCount").get<size_t>(),
            animation.at("frameDuration").get<size_t>());
    }

    for (const auto& font : data.value("Fonts", json::array()))
        AddFont(font.at("name").get<std::string>(), font.at("path").get<std::string>());
}

void AssetManager::AddTexture(const std::string &name, const std::string &path)
{
    sf::Texture texture;
    if (!texture.loadFromFile(PathUtils::ResolveDataPath(path)))
        throw std::runtime_error("Cannot load texture: " + path);
    _textures.insert_or_assign(name, std::move(texture));
}

void AssetManager::AddAnimation(const std::string &name, const std::string &textureName, const size_t frameCount,
    const size_t frameDuration)
{
    _animations.emplace(name, Animation(GetTexture(textureName), frameCount, frameDuration));
}

void AssetManager::AddFont(const std::string &name, const std::string &path)
{
    sf::Font font;
    if (!font.openFromFile(PathUtils::ResolveDataPath(path)))
        throw std::runtime_error("Cannot load font: " + path);
    _fonts.insert_or_assign(name, std::move(font));
}

const sf::Texture& AssetManager::GetTexture(const std::string &name) const
{
    const auto it = _textures.find(name);
    if (it == _textures.end())
        throw std::out_of_range("Texture not found: " + name);
    return it->second;
}

const Animation& AssetManager::GetAnimation(const std::string &name) const
{
    const auto it = _animations.find(name);
    if (it == _animations.end())
        throw std::out_of_range("Animation not found: " + name);
    return it->second;
}

const sf::Font& AssetManager::GetFont(const std::string &name) const
{
    const auto it = _fonts.find(name);
    if (it == _fonts.end())
        throw std::out_of_range("Font not found: " + name);
    return it->second;
}

