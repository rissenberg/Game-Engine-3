#include "InputManager.h"

#include <imgui-SFML.h>
#include <iostream>

#include "../GameEngine.h"
#include "imgui.h"

InputManager::InputManager(sf::RenderWindow& window, GameEngine& gameEngine)
    : _window(window), _gameEngine(gameEngine)
{
}

void InputManager::RegisterInput(const size_t scene,
    const sf::Keyboard::Key key, std::shared_ptr<InputAction> action)
{
    _actionKeyMaps[scene][key] = action;
}

void InputManager::RegisterInput(const size_t scene,
    const sf::Mouse::Button btn, std::shared_ptr<InputAction> action)
{
    _actionMouseBtnMaps[scene][btn] = action;
}

void InputManager::RegisterInput(const size_t scene,
    const sf::Mouse::Wheel wheel, std::shared_ptr<InputAction> action)
{
    _actionMouseWheelMaps[scene][wheel] = action;
}

void InputManager::RegisterInput(const size_t scene, const MouseMove mv,
    std::shared_ptr<InputAction> action)
{
    _actionMouseMoveMaps[scene][mv] = action;
}

bool InputManager::ProcessInput(const size_t scene)
{
    bool res = false;

    auto resetEnded = [](auto& maps)
    {
        for (auto& [_, actionMap] : maps)
        {
            for (auto& [__, action] : actionMap)
            {
                if (action->Type() == End)
                    action->Type() = None;
            }
        }
    };

    resetEnded(_actionKeyMaps);
    resetEnded(_actionMouseBtnMaps);
    resetEnded(_actionMouseWheelMaps);
    resetEnded(_actionMouseMoveMaps);

    while (const std::optional event = _window.pollEvent())
    {
        ImGui::SFML::ProcessEvent(_window, *event);
        res = true;

        if (event->is<sf::Event::Closed>())
        {
            _gameEngine.Quit();
            continue;
        }

        if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>())
        {
            const auto sceneIt = _actionKeyMaps.find(scene);
            if (sceneIt != _actionKeyMaps.end())
            {
                const auto actionIt = sceneIt->second.find(keyPressed->code);
                if (actionIt != sceneIt->second.end())
                    actionIt->second->Type() = Start;
            }
        }
        else if (const auto* keyReleased = event->getIf<sf::Event::KeyReleased>())
        {
            const auto sceneIt = _actionKeyMaps.find(scene);
            if (sceneIt != _actionKeyMaps.end())
            {
                const auto actionIt = sceneIt->second.find(keyReleased->code);
                if (actionIt != sceneIt->second.end())
                    actionIt->second->Type() = End;
            }
        }
        else if (const auto* btnPressed = event->getIf<sf::Event::MouseButtonPressed>())
        {
            const auto sceneIt = _actionMouseBtnMaps.find(scene);
            if (sceneIt != _actionMouseBtnMaps.end())
            {
                const auto actionIt = sceneIt->second.find(btnPressed->button);
                if (actionIt != sceneIt->second.end())
                    actionIt->second->Type() = Start;
            }
        }
        else if (const auto* btnReleased = event->getIf<sf::Event::MouseButtonReleased>())
        {
            const auto sceneIt = _actionMouseBtnMaps.find(scene);
            if (sceneIt != _actionMouseBtnMaps.end())
            {
                const auto actionIt = sceneIt->second.find(btnReleased->button);
                if (actionIt != sceneIt->second.end())
                    actionIt->second->Type() = End;
            }
        }
        else if (const auto* wheel = event->getIf<sf::Event::MouseWheelScrolled>())
        {
            const auto sceneIt = _actionMouseWheelMaps.find(scene);
            if (sceneIt != _actionMouseWheelMaps.end())
            {
                const auto actionIt = sceneIt->second.find(wheel->wheel);
                if (actionIt != sceneIt->second.end())
                {
                    actionIt->second->Type() = Start;
                    actionIt->second->Value() = static_cast<short>(wheel->delta);
                }
            }
        }
        else if (const auto* moved = event->getIf<sf::Event::MouseMoved>())
        {
            const auto sceneIt = _actionMouseMoveMaps.find(scene);
            if (sceneIt != _actionMouseMoveMaps.end())
            {
                const auto actionIt = sceneIt->second.find(MouseMove::Move);
                if (actionIt != sceneIt->second.end())
                {
                    actionIt->second->Type() = Start;
                    actionIt->second->Value2() = moved->position;
                }
            }
        }
    }

    return res;
}
