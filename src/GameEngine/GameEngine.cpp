#include "GameEngine.h"

#include <imgui-SFML.h>
#include <imgui.h>
#include <stdexcept>

#include "../Game/Scenes/Menu/MenuScene.h"

void GameEngine::Render()
{
    if (_scenes.contains(_currentScene))
        CurrentScene()->Render();

    ImGui::SFML::Render(_window);
    _window.display();
}

GameEngine::GameEngine(const GameEngineConfiguration& config)
    : _config(config), _isRunning(false), _currentScene(0)
{
    _window.create(sf::VideoMode({GameEngineConfiguration::Width, GameEngineConfiguration::Height}),
        "Engine Lab 3");
    _window.setFramerateLimit(60);

    if (!ImGui::SFML::Init(_window))
        throw std::runtime_error("Cannot initialize ImGui-SFML");

    _inputManager = std::make_shared<InputManager>(_window, *this);
}

void GameEngine::Initialize()
{
    _assetManager.LoadFromFile(GameEngineConfiguration::AssetsFile);
    LoadScene<MenuScene>(*this);
    _isRunning = true;
}

void GameEngine::Run()
{
    Initialize();

    while (_isRunning && _window.isOpen())
    {
        const float delta = _deltaClock.restart().asSeconds();
        _inputManager->ProcessInput(_currentScene);

        if (_scenes.contains(_currentScene))
            CurrentScene()->Update(delta);

        ImGui::SFML::Update(_window, sf::seconds(delta));
        Render();
    }

    ImGui::SFML::Shutdown();
}

void GameEngine::Quit()
{
    _isRunning = false;
    _window.close();
}
