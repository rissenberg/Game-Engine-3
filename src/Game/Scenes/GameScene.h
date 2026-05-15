#ifndef GAMESCENE_H
#define GAMESCENE_H

#include <nlohmann/json.hpp>

#include "../../GameEngine/Scene.h"
#include "../Components.h"

enum class RenderMode
{
    Textures,
    Colliders,
    Grid
};

class GameScene final : public Scene
{
    nlohmann::json _config;
    float _elapsedTime = 0.f;
    bool _paused = false;
    RenderMode _renderMode = RenderMode::Textures;
    sf::View _worldView;
    sf::View _uiView;

    void LoadConfig();
    void LoadLevel();
    sf::Vector2f GridToWorld(int x, int y) const;

    int CreateTexturedEntity(const std::string& textureName, sf::Vector2f position, bool centered);
    int CreatePlayer(sf::Vector2f position);
    int CreateTile(const std::string& textureName, sf::Vector2f position, bool brick = false);
    int CreateFinish(sf::Vector2f position);
    int CreateBullet(sf::Vector2f position, int direction);

    void HandleInput();
    void UpdatePhysics();
    void UpdateBullets();
    void UpdateAnimations();
    void UpdateCamera();
    void SaveBestTime() const;

    void DrawTextures();
    void DrawColliders();
    void DrawGrid();
    void DrawHud();
    void DrawDebugWindow();

    bool Intersects(int a, int b) const;
    sf::FloatRect Bounds(int entity) const;

public:
    explicit GameScene(GameEngine& gameEngine);

    void Init() override;
    void Update(float delta) override;
    void Render() override;
};

#endif //GAMESCENE_H
