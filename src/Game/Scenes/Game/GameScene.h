#ifndef GAMESCENE_H
#define GAMESCENE_H

#include <cstddef>
#include <memory>

#include <nlohmann/json.hpp>

#include "../../../GameEngine/Scene.h"
#include "../../Components.h"
#include "../../../Sample/Components/GameSystemsContext.h"

class RenderSystem;

class GameScene final : public Scene
{
    static constexpr float TileSize = 64.f;
    static constexpr float WindowWidth = 1280.f;
    static constexpr float WindowHeight = 768.f;
    static constexpr float HorizontalAcceleration = 1.00f;
    static constexpr float GroundFriction = 0.5f;
    static constexpr float AirFriction = 0.08f;

    nlohmann::json _config;
    float _elapsedTime = 0.f;
    bool _paused = false;
    bool _backWasPressed = false;
    bool _pauseWasPressed = false;
    RenderMode _renderMode = RenderMode::Textures;
    sf::View _worldView;
    sf::View _uiView;
    GameSystemsContext _systemsContext;
    std::shared_ptr<RenderSystem> _renderSystem;

    void LoadConfig();
    void LoadLevel();
    sf::Vector2f GridToWorld(int x, int y) const;

    int CreateTexturedEntity(const std::string& textureName, sf::Vector2f position, bool centered);
    int CreatePlayer(sf::Vector2f position);
    int CreateTile(const std::string& textureName, sf::Vector2f position, bool brick = false);
    int CreateFinish(sf::Vector2f position);

    void SaveBestTime() const;

public:
    explicit GameScene(GameEngine& gameEngine);

    void Init() override;
    void Update(float delta) override;
    void Render() override;
};

#endif //GAMESCENE_H
