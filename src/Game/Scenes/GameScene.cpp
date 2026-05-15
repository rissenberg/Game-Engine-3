#include "GameScene.h"

#include <cmath>
#include <fstream>
#include <iomanip>
#include <sstream>

#include <imgui-SFML.h>
#include <imgui.h>

#include "../../GameEngine/GameEngine.h"
#include "../../GameEngine/PathUtils.h"
#include "../AssetNames.h"
#include "MenuScene.h"

using json = nlohmann::json;

namespace
{
    constexpr float TileSize = 64.f;
    constexpr float WindowWidth = 1280.f;
    constexpr float WindowHeight = 768.f;
    constexpr float HorizontalAcceleration = 1.00f;
    constexpr float GroundFriction = 0.5f;
    constexpr float AirFriction = 0.08f;
    constexpr size_t PlayerIdleFrame = 1;

    float MoveTowards(const float current, const float target, const float step)
    {
        if (current < target)
            return std::min(current + step, target);
        if (current > target)
            return std::max(current - step, target);
        return current;
    }
}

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
    RegisterAction(sf::Keyboard::Key::Escape, Actions::Back);
    RegisterAction(sf::Keyboard::Key::P, Actions::TogglePause);

    LoadConfig();
    LoadLevel();
}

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

        if (name == "Player")
            CreatePlayer(position);
        else if (name == "Tile")
            CreateTile(_config["Tile"]["BaseTexture"].get<std::string>(), position);
        else if (name == "Brick")
            CreateTile(_config["Brick"]["BaseTexture"].get<std::string>(), position, true);
        else if (name == "Finish")
            CreateFinish(position);
        else
        {
            const auto& decorations = _config["Decorations"];
            const auto found = std::ranges::find_if(decorations, [&](const json& decor)
            {
                return decor.at("Name").get<std::string>() == name;
            });
            if (found != decorations.end())
            {
                const int entity = CreateTexturedEntity(found->at("BaseTexture").get<std::string>(), position, true);
                world.GetStorage<DecorTag>().Add(entity, DecorTag {});
                if (name == "PipeLeft" || name == "PipeRight" ||
                    name == "PipeUpLeft" || name == "PipeUpRight")
                    world.GetStorage<TileTag>().Add(entity, TileTag {});
            }
        }
    }
}

int GameScene::CreateTexturedEntity(const std::string& textureName, const sf::Vector2f position, const bool centered)
{
    const int entity = world.CreateEntity();
    const auto& texture = gameEngine.Assets().GetTexture(textureName);
    const auto size = texture.getSize();

    world.GetStorage<TransformComponent>().Add(entity, TransformComponent {position, position});
    world.GetStorage<SpriteComponent>().Add(entity, SpriteComponent {
        &texture,
        sf::Vector2i(static_cast<int>(size.x), static_cast<int>(size.y))
    });
    if (centered)
        world.GetStorage<BoundingBoxComponent>().Add(entity, BoundingBoxComponent {
            sf::Vector2f(static_cast<float>(size.x), static_cast<float>(size.y))
        });
    return entity;
}

int GameScene::CreatePlayer(const sf::Vector2f position)
{
    const int entity = world.CreateEntity();
    const auto& player = _config["Player"];
    const auto& baseAnimation = gameEngine.Assets().GetAnimation(player["BasePose"].get<std::string>());

    world.GetStorage<TransformComponent>().Add(entity, TransformComponent {position, position});
    world.GetStorage<SpriteComponent>().Add(entity, SpriteComponent {&baseAnimation.GetTexture(), baseAnimation.Size()});
    world.GetStorage<VelocityComponent>().Add(entity, VelocityComponent {
        {},
        player["SX"].get<float>(),
        player["JY"].get<float>(),
        player["SM"].get<float>()
    });
    world.GetStorage<GravityComponent>().Add(entity, GravityComponent {player["GY"].get<float>()});
    world.GetStorage<BoundingBoxComponent>().Add(entity, BoundingBoxComponent {
        {player["Bbox"][0].get<float>(), player["Bbox"][1].get<float>()}
    });
    world.GetStorage<PlayerTag>().Add(entity, PlayerTag {position, 1, false});

    AnimatorComponent animator;
    for (const auto& animationName : player["Animations"])
    {
        const auto name = animationName.get<std::string>();
        animator.Animations[name] = &gameEngine.Assets().GetAnimation(name);
    }
    world.GetStorage<AnimatorComponent>().Add(entity, animator);
    world.GetStorage<AnimationStateComponent>().Add(entity, AnimationStateComponent {
        player["BasePose"].get<std::string>(), 0, 0, true, false, false
    });

    const int camera = world.CreateEntity();
    world.GetStorage<DefaultCameraTag>().Add(camera, DefaultCameraTag {});
    world.GetStorage<FollowXCameraTag>().Add(camera, FollowXCameraTag {entity});
    return entity;
}

int GameScene::CreateTile(const std::string& textureName, const sf::Vector2f position, const bool brick)
{
    const int entity = CreateTexturedEntity(textureName, position, true);
    world.GetStorage<TileTag>().Add(entity, TileTag {});
    if (brick)
        world.GetStorage<BrickTag>().Add(entity, BrickTag {});
    return entity;
}

int GameScene::CreateFinish(const sf::Vector2f position)
{
    const int entity = CreateTexturedEntity(Assets::Finish, position, true);
    world.GetStorage<FinishTag>().Add(entity, FinishTag {});
    return entity;
}

int GameScene::CreateBullet(const sf::Vector2f position, const int direction)
{
    const int entity = CreateTexturedEntity(_config["Bullet"]["BaseTexture"].get<std::string>(), position, true);
    world.GetStorage<BulletTag>().Add(entity, BulletTag {direction});
    world.GetStorage<VelocityComponent>().Add(entity, VelocityComponent {
        {direction * _config["Bullet"]["SX"].get<float>(), 0.f},
        0.f,
        0.f,
        _config["Bullet"]["SX"].get<float>()
    });
    world.GetStorage<CircleColliderComponent>().Add(entity, CircleColliderComponent {
        _config["Bullet"]["Radius"].get<float>()
    });
    return entity;
}

void GameScene::Update(const float delta)
{
    if (actionMap[Actions::Back]->Type() == Start)
    {
        gameEngine.LoadScene<MenuScene>(gameEngine);
        return;
    }

    if (actionMap[Actions::TogglePause]->Type() == Start)
        _paused = !_paused;

    if (!_paused)
    {
        _elapsedTime += delta;
        HandleInput();
        UpdatePhysics();
        UpdateBullets();
        UpdateAnimations();
        UpdateCamera();
    }
}

void GameScene::HandleInput()
{
    auto& players = world.GetStorage<PlayerTag>();
    auto& transforms = world.GetStorage<TransformComponent>();
    auto& velocities = world.GetStorage<VelocityComponent>();
    auto& animationStates = world.GetStorage<AnimationStateComponent>();

    for (const int entity : players.Entities())
    {
        auto& player = players.Get(entity);
        auto& velocity = velocities.Get(entity);
        auto& animation = animationStates.Get(entity);

        const bool moveLeft = actionMap[Actions::MoveLeft]->Type() == Start;
        const bool moveRight = actionMap[Actions::MoveRight]->Type() == Start;

        if (moveLeft && !moveRight)
        {
            velocity.Value.x = MoveTowards(velocity.Value.x, -velocity.MoveSpeed, HorizontalAcceleration);
            player.Facing = -1;
        }
        else if (moveRight && !moveLeft)
        {
            velocity.Value.x = MoveTowards(velocity.Value.x, velocity.MoveSpeed, HorizontalAcceleration);
            player.Facing = 1;
        }
        else
        {
            const float friction = player.OnGround ? GroundFriction : AirFriction;
            velocity.Value.x = MoveTowards(velocity.Value.x, 0.f, friction);
        }

        if (actionMap[Actions::Jump]->Type() == Start && player.OnGround)
        {
            velocity.Value.y = -velocity.JumpSpeed;
            player.OnGround = false;
        }
        if (actionMap[Actions::Shoot]->Type() == Start)
        {
            const auto pos = transforms.Get(entity).Position + sf::Vector2f(player.Facing * 36.f, -8.f);
            CreateBullet(pos, player.Facing);
            animation.Current = "RunAnim";
        }

        animation.Current = _config["Player"]["BasePose"].get<std::string>();
        animation.Playing = player.OnGround && std::abs(velocity.Value.x) > 0.01f;
        if (!animation.Playing)
        {
            const auto& idleAnimation = *world.GetStorage<AnimatorComponent>().Get(entity).Animations.at(animation.Current);
            animation.Frame = std::min(PlayerIdleFrame, idleAnimation.FrameCount() - 1);
            animation.Tick = 0;
        }
    }
}

void GameScene::UpdatePhysics()
{
    auto& transforms = world.GetStorage<TransformComponent>();
    auto& velocities = world.GetStorage<VelocityComponent>();
    auto& players = world.GetStorage<PlayerTag>();
    auto& gravity = world.GetStorage<GravityComponent>();
    auto& tiles = world.GetStorage<TileTag>();
    auto& finishes = world.GetStorage<FinishTag>();
    auto& bricks = world.GetStorage<BrickTag>();

    const std::vector<int> solidTiles(tiles.Entities().begin(), tiles.Entities().end());
    std::vector<int> bricksToRemove;

    for (const int entity : players.Entities())
    {
        auto& transform = transforms.Get(entity);
        auto& velocity = velocities.Get(entity);
        auto& player = players.Get(entity);

        transform.PreviousPosition = transform.Position;
        velocity.Value.y += gravity.Get(entity).Value;
        velocity.Value.x = std::clamp(velocity.Value.x, -velocity.MaxSpeed, velocity.MaxSpeed);
        velocity.Value.y = std::clamp(velocity.Value.y, -velocity.MaxSpeed, velocity.MaxSpeed);
        player.OnGround = false;

        transform.Position.x += velocity.Value.x;
        for (const int tile : solidTiles)
        {
            if (!world.IsEntityAlive(tile))
                continue;

            const auto playerBounds = Bounds(entity);
            const auto tileBounds = Bounds(tile);
            const sf::FloatRect previousPlayerBounds(
                {transform.PreviousPosition.x - playerBounds.size.x / 2.f,
                    transform.PreviousPosition.y - playerBounds.size.y / 2.f},
                playerBounds.size);
            const auto intersection = playerBounds.findIntersection(tileBounds);
            const bool wasVerticallyInside =
                previousPlayerBounds.position.y + previousPlayerBounds.size.y > tileBounds.position.y + 1.f &&
                previousPlayerBounds.position.y < tileBounds.position.y + tileBounds.size.y - 1.f;

            if (intersection.has_value() && wasVerticallyInside)
            {
                if (velocity.Value.x > 0.f)
                    transform.Position.x = tileBounds.position.x - playerBounds.size.x / 2.f;
                else if (velocity.Value.x < 0.f)
                    transform.Position.x = tileBounds.position.x + tileBounds.size.x + playerBounds.size.x / 2.f;
                velocity.Value.x = 0.f;
            }
        }

        transform.Position.y += velocity.Value.y;
        for (const int tile : solidTiles)
        {
            if (!world.IsEntityAlive(tile))
                continue;

            if (!Intersects(entity, tile))
                continue;

            if (velocity.Value.y > 0.f)
            {
                transform.Position.y = Bounds(tile).position.y - Bounds(entity).size.y / 2.f;
                player.OnGround = true;
            }
            else if (velocity.Value.y < 0.f)
            {
                transform.Position.y = Bounds(tile).position.y + Bounds(tile).size.y + Bounds(entity).size.y / 2.f;
                if (bricks.Has(tile) && std::ranges::find(bricksToRemove, tile) == bricksToRemove.end())
                    bricksToRemove.push_back(tile);
            }
            velocity.Value.y = 0.f;
        }

        for (const int finish : finishes.Entities())
        {
            if (Intersects(entity, finish))
            {
                SaveBestTime();
                gameEngine.LoadScene<MenuScene>(gameEngine);
                return;
            }
        }

        if (transform.Position.y > WindowHeight + 160.f)
        {
            transform.Position = player.Spawn;
            velocity.Value = {};
        }
    }

    for (const int brick : bricksToRemove)
    {
        if (world.IsEntityAlive(brick))
            world.RemoveEntity(brick);
    }
}

void GameScene::UpdateBullets()
{
    auto& transforms = world.GetStorage<TransformComponent>();
    auto& velocities = world.GetStorage<VelocityComponent>();
    auto& bullets = world.GetStorage<BulletTag>();
    auto& bricks = world.GetStorage<BrickTag>();

    std::vector<int> remove;
    for (const int bullet : bullets.Entities())
    {
        auto& transform = transforms.Get(bullet);
        transform.PreviousPosition = transform.Position;
        transform.Position += velocities.Get(bullet).Value;

        if (transform.Position.x < _worldView.getCenter().x - WindowWidth ||
            transform.Position.x > _worldView.getCenter().x + WindowWidth)
        {
            remove.push_back(bullet);
            continue;
        }

        for (const int brick : bricks.Entities())
        {
            if (Intersects(bullet, brick))
            {
                remove.push_back(bullet);
                remove.push_back(brick);
                break;
            }
        }
    }

    for (const int entity : remove)
    {
        if (world.IsEntityAlive(entity))
            world.RemoveEntity(entity);
    }
}

void GameScene::UpdateAnimations()
{
    auto& states = world.GetStorage<AnimationStateComponent>();
    auto& animators = world.GetStorage<AnimatorComponent>();
    auto& sprites = world.GetStorage<SpriteComponent>();

    for (const int entity : states.Entities())
    {
        auto& state = states.Get(entity);
        auto& animator = animators.Get(entity);
        const auto animationIt = animator.Animations.find(state.Current);
        if (animationIt == animator.Animations.end())
            continue;

        const auto& animation = *animationIt->second;
        sprites.Get(entity).Texture = &animation.GetTexture();
        sprites.Get(entity).Size = animation.Size();

        if (!state.Playing)
            continue;

        if (++state.Tick >= animation.FrameDuration())
        {
            state.Tick = 0;
            ++state.Frame;
            if (state.Frame >= animation.FrameCount())
            {
                if (state.Loop)
                    state.Frame = 0;
                else
                    state.Finished = true;
            }
        }
    }
}

void GameScene::UpdateCamera()
{
    auto& cameras = world.GetStorage<FollowXCameraTag>();
    auto& transforms = world.GetStorage<TransformComponent>();
    for (const int camera : cameras.Entities())
    {
        const int target = cameras.Get(camera).Target;
        if (world.IsEntityAlive(target))
        {
            const float centerX = std::max(WindowWidth / 2.f, transforms.Get(target).Position.x);
            _worldView.setCenter({centerX, WindowHeight / 2.f});
        }
    }
}

sf::FloatRect GameScene::Bounds(const int entity) const
{
    auto& mutableWorld = const_cast<World&>(world);
    const auto& transform = mutableWorld.GetStorage<TransformComponent>().Get(entity);

    if (mutableWorld.GetStorage<BoundingBoxComponent>().Has(entity))
    {
        const auto& box = mutableWorld.GetStorage<BoundingBoxComponent>().Get(entity);
        return {{transform.Position.x - box.Size.x / 2.f, transform.Position.y - box.Size.y / 2.f}, box.Size};
    }

    const auto& circle = mutableWorld.GetStorage<CircleColliderComponent>().Get(entity);
    return {{transform.Position.x - circle.Radius, transform.Position.y - circle.Radius},
        {circle.Radius * 2.f, circle.Radius * 2.f}};
}

bool GameScene::Intersects(const int a, const int b) const
{
    return Bounds(a).findIntersection(Bounds(b)).has_value();
}

void GameScene::SaveBestTime() const
{
    float best = 0.f;
    {
        std::ifstream file("best_time.txt");
        file >> best;
    }

    if (best <= 0.f || _elapsedTime < best)
    {
        std::ofstream file("best_time.txt");
        file << _elapsedTime;
    }
}

void GameScene::Render()
{
    auto& window = gameEngine.Window();
    window.clear(sf::Color(100, 100, 255));
    window.setView(_worldView);

    if (_renderMode == RenderMode::Textures)
        DrawTextures();
    else if (_renderMode == RenderMode::Colliders)
        DrawColliders();
    else
    {
        DrawTextures();
        DrawGrid();
    }

    window.setView(_uiView);
    DrawHud();
    DrawDebugWindow();
}

void GameScene::DrawTextures()
{
    auto& window = gameEngine.Window();
    auto& transforms = world.GetStorage<TransformComponent>();
    auto& sprites = world.GetStorage<SpriteComponent>();
    auto& states = world.GetStorage<AnimationStateComponent>();
    auto& players = world.GetStorage<PlayerTag>();

    for (const int entity : sprites.Entities())
    {
        const auto& spriteComponent = sprites.Get(entity);
        if (!spriteComponent.Texture)
            continue;

        sf::Sprite sprite(*spriteComponent.Texture);
        if (states.Has(entity))
        {
            const auto& state = states.Get(entity);
            const auto& animation = *world.GetStorage<AnimatorComponent>().Get(entity).Animations.at(state.Current);
            sprite.setTextureRect(animation.FrameRect(state.Frame));
        }

        const auto& transform = transforms.Get(entity);
        sprite.setOrigin({spriteComponent.Size.x / 2.f, spriteComponent.Size.y / 2.f});
        sprite.setPosition(transform.Position);
        if (players.Has(entity))
            sprite.setScale({static_cast<float>(players.Get(entity).Facing), 1.f});
        window.draw(sprite);
    }
}

void GameScene::DrawColliders()
{
    auto& window = gameEngine.Window();
    auto& transforms = world.GetStorage<TransformComponent>();
    auto& boxes = world.GetStorage<BoundingBoxComponent>();
    auto& circles = world.GetStorage<CircleColliderComponent>();

    for (const int entity : boxes.Entities())
    {
        const auto& box = boxes.Get(entity);
        sf::RectangleShape shape(box.Size);
        shape.setOrigin(box.Size / 2.f);
        shape.setPosition(transforms.Get(entity).Position);
        shape.setFillColor(sf::Color::Transparent);
        shape.setOutlineColor(sf::Color::Green);
        shape.setOutlineThickness(2.f);
        window.draw(shape);
    }

    for (const int entity : circles.Entities())
    {
        const auto& circle = circles.Get(entity);
        sf::CircleShape shape(circle.Radius);
        shape.setOrigin({circle.Radius, circle.Radius});
        shape.setPosition(transforms.Get(entity).Position);
        shape.setFillColor(sf::Color::Transparent);
        shape.setOutlineColor(sf::Color::Yellow);
        shape.setOutlineThickness(2.f);
        window.draw(shape);
    }
}

void GameScene::DrawGrid()
{
    auto& window = gameEngine.Window();
    const float left = _worldView.getCenter().x - WindowWidth / 2.f;
    const float right = _worldView.getCenter().x + WindowWidth / 2.f;

    sf::VertexArray lines(sf::PrimitiveType::Lines);
    for (float x = std::floor(left / TileSize) * TileSize; x <= right; x += TileSize)
    {
        lines.append({{x, 0.f}, sf::Color(255, 255, 255, 80)});
        lines.append({{x, WindowHeight}, sf::Color(255, 255, 255, 80)});
    }
    for (float y = 0.f; y <= WindowHeight; y += TileSize)
    {
        lines.append({{left, y}, sf::Color(255, 255, 255, 80)});
        lines.append({{right, y}, sf::Color(255, 255, 255, 80)});
    }
    window.draw(lines);
}

void GameScene::DrawHud()
{
    std::ostringstream text;
    text << "Time: " << std::fixed << std::setprecision(2) << _elapsedTime << "s";
    if (_paused)
        text << "  PAUSE";

    sf::Text hud(gameEngine.Assets().GetFont(Assets::BaseFont));
    hud.setString(text.str());
    hud.setCharacterSize(24);
    hud.setFillColor(sf::Color::White);
    hud.setOutlineColor(sf::Color::Black);
    hud.setOutlineThickness(2.f);
    hud.setPosition({20.f, 16.f});
    gameEngine.Window().draw(hud);
}

void GameScene::DrawDebugWindow()
{
    ImGui::Begin("Render");
    int mode = static_cast<int>(_renderMode);
    ImGui::RadioButton("Textures", &mode, 0);
    ImGui::RadioButton("Colliders", &mode, 1);
    ImGui::RadioButton("Grid", &mode, 2);
    _renderMode = static_cast<RenderMode>(mode);

    if (ImGui::BeginTabBar("AssetsTabs"))
    {
        if (ImGui::BeginTabItem("Textures"))
        {
            for (const auto& [name, texture] : gameEngine.Assets().GetTextures())
                ImGui::Button(name.c_str(), ImVec2(180.f, 28.f));
            ImGui::EndTabItem();
        }
        if (ImGui::BeginTabItem("Animations"))
        {
            for (const auto& [name, animation] : gameEngine.Assets().GetAnimations())
                ImGui::Button(name.c_str(), ImVec2(180.f, 28.f));
            ImGui::EndTabItem();
        }
        if (ImGui::BeginTabItem("Fonts"))
        {
            for (const auto& [name, font] : gameEngine.Assets().GetFonts())
                ImGui::Button(name.c_str(), ImVec2(180.f, 28.f));
            ImGui::EndTabItem();
        }
        ImGui::EndTabBar();
    }
    ImGui::End();
}
