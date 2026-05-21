#include "GameScene.h"

#include <memory>

#include "../../AssetNames.h"
#include "../../../GameEngine/GameEngine.h"
#include "../../../Sample/Systems/AnimationSystem.h"
#include "../../../Sample/Systems/BulletSystem.h"
#include "../../../Sample/Systems/CameraSystem.h"
#include "../../../Sample/Systems/PhysicsSystem.h"
#include "../../../Sample/Systems/PlayerInputSystem.h"
#include "../../../Sample/Systems/RenderSystem.h"
#include "../Menu/MenuScene.h"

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

    _systemsContext.Config = &_config;
    _systemsContext.Assets = &gameEngine.Assets();
    _systemsContext.Actions = &actionMap;
    _systemsContext.Window = &gameEngine.Window();
    _systemsContext.WorldView = &_worldView;
    _systemsContext.UiView = &_uiView;
    _systemsContext.CurrentRenderMode = &_renderMode;
    _systemsContext.ElapsedTime = &_elapsedTime;
    _systemsContext.Paused = &_paused;
    _systemsContext.TileSize = TileSize;
    _systemsContext.WindowWidth = WindowWidth;
    _systemsContext.WindowHeight = WindowHeight;
    _systemsContext.HorizontalAcceleration = HorizontalAcceleration;
    _systemsContext.GroundFriction = GroundFriction;
    _systemsContext.AirFriction = AirFriction;
    _systemsContext.FinishLevel = [this]
    {
        SaveBestTime();
        gameEngine.LoadScene<MenuScene>(gameEngine);
    };

    _renderSystem = std::make_shared<RenderSystem>(world, _systemsContext);

    systemsManager
        .AddSystem(std::make_shared<PlayerInputSystem>(world, _systemsContext))
        .AddSystem(std::make_shared<PhysicsSystem>(world, _systemsContext))
        .AddSystem(std::make_shared<BulletSystem>(world, _systemsContext))
        .AddSystem(std::make_shared<AnimationSystem>(world))
        .AddSystem(std::make_shared<CameraSystem>(world, _systemsContext))
        .AddSystem(_renderSystem);
}
