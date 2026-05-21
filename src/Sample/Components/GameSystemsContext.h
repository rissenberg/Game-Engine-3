#ifndef GAME_SYSTEMS_CONTEXT_H
#define GAME_SYSTEMS_CONTEXT_H

#include <functional>
#include <memory>
#include <string>
#include <unordered_map>

#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Graphics/View.hpp>
#include <nlohmann/json.hpp>

#include "../../GameEngine/Assets/AssetManager.h"
#include "../../GameEngine/Input/InputAction.h"
#include "RenderMode.h"

struct GameSystemsContext
{
    nlohmann::json* Config = nullptr;
    const AssetManager* Assets = nullptr;
    std::unordered_map<std::string, std::shared_ptr<InputAction>>* Actions = nullptr;
    sf::RenderWindow* Window = nullptr;
    sf::View* WorldView = nullptr;
    sf::View* UiView = nullptr;
    RenderMode* CurrentRenderMode = nullptr;
    float* ElapsedTime = nullptr;
    bool* Paused = nullptr;
    std::function<void()> FinishLevel;

    float Delta = 0.f;
    float TileSize = 64.f;
    float WindowWidth = 1280.f;
    float WindowHeight = 768.f;
    float HorizontalAcceleration = 1.f;
    float GroundFriction = 0.5f;
    float AirFriction = 0.08f;
};

#endif //GAME_SYSTEMS_CONTEXT_H
