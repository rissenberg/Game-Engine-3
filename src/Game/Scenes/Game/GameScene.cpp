#include "GameScene.h"

#include "../../AssetNames.h"

GameScene::GameScene(GameEngine& gameEngine)
    : Scene(gameEngine),
      _worldView(sf::FloatRect({0.f, 0.f}, {WindowWidth, WindowHeight})),
      _uiView(sf::FloatRect({0.f, 0.f}, {WindowWidth, WindowHeight}))
{
}

void GameScene::Init()
{
    RegisterAction(sf::Keyboard::Key::A, Actions::MoveLeft);
    RegisterAction(sf::Keyboard::Key::D, Actions::MoveRight);
    RegisterAction(sf::Keyboard::Key::W, Actions::Jump);
    RegisterAction(sf::Keyboard::Key::Space, Actions::Shoot);
    RegisterAction(sf::Keyboard::Key::Q, Actions::Back);
    RegisterAction(sf::Keyboard::Key::Escape, Actions::TogglePause);

    LoadConfig();
    LoadLevel();
}
