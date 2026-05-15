#include "GameScene.h"

#include <algorithm>
#include <cmath>
#include <iomanip>
#include <sstream>
#include <unordered_map>
#include <vector>

#include <SFML/Graphics/RenderTexture.hpp>

#include <imgui-SFML.h>
#include <imgui.h>

#include "../../../GameEngine/GameEngine.h"
#include "../../AssetNames.h"

namespace
{
    sf::Vector2f PreviewSize(const sf::Vector2i size)
    {
        constexpr float MinPreviewSide = 32.f;
        constexpr float MaxPreviewSide = 96.f;

        const float width = static_cast<float>(size.x);
        const float height = static_cast<float>(size.y);
        if (width <= 0.f || height <= 0.f)
            return {MinPreviewSide, MinPreviewSide};

        const float largestSide = std::max(width, height);
        float scale = MaxPreviewSide / largestSide;
        if (largestSide < MinPreviewSide)
            scale = MinPreviewSide / largestSide;

        return {width * scale, height * scale};
    }

    sf::Vector2f PreviewSize(const sf::Vector2u size)
    {
        return PreviewSize(sf::Vector2i(static_cast<int>(size.x), static_cast<int>(size.y)));
    }

    size_t PreviewFrame(const Animation& animation)
    {
        if (animation.FrameCount() <= 1)
            return 0;

        const double frameDuration = std::max<size_t>(1, animation.FrameDuration());
        const auto frame = static_cast<size_t>(ImGui::GetTime() * 60.0 / frameDuration);
        return frame % animation.FrameCount();
    }

    sf::RenderTexture& FontPreview(const std::string& name, const sf::Font& font)
    {
        static std::unordered_map<std::string, sf::RenderTexture> previews;

        auto [it, inserted] = previews.try_emplace(name);
        auto& preview = it->second;
        if (inserted && !preview.resize({220, 52}))
            return preview;

        preview.clear(sf::Color(34, 36, 44));

        sf::RectangleShape border({218.f, 50.f});
        border.setPosition({1.f, 1.f});
        border.setFillColor(sf::Color(48, 52, 64));
        border.setOutlineColor(sf::Color(90, 96, 116));
        border.setOutlineThickness(1.f);
        preview.draw(border);

        sf::Text text(font);
        text.setString(name);
        text.setCharacterSize(24);
        text.setFillColor(sf::Color::White);
        text.setPosition({14.f, 10.f});
        preview.draw(text);

        preview.display();
        return preview;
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
    auto& bullets = world.GetStorage<BulletTag>();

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
        else if (bullets.Has(entity))
            sprite.setScale({static_cast<float>(bullets.Get(entity).Direction), 1.f});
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
            {
                ImGui::PushID(name.c_str());
                ImGui::TextUnformatted(name.c_str());
                ImGui::Image(texture, PreviewSize(texture.getSize()), sf::Color::White, sf::Color(255, 255, 255, 80));
                ImGui::Separator();
                ImGui::PopID();
            }
            ImGui::EndTabItem();
        }
        if (ImGui::BeginTabItem("Animations"))
        {
            for (const auto& [name, animation] : gameEngine.Assets().GetAnimations())
            {
                ImGui::PushID(name.c_str());
                ImGui::Text("%s (%zu frames)", name.c_str(), animation.FrameCount());

                sf::Sprite sprite(animation.GetTexture());
                sprite.setTextureRect(animation.FrameRect(PreviewFrame(animation)));
                ImGui::Image(sprite, PreviewSize(animation.Size()), sf::Color::White, sf::Color(255, 255, 255, 80));

                ImGui::Separator();
                ImGui::PopID();
            }
            ImGui::EndTabItem();
        }
        if (ImGui::BeginTabItem("Fonts"))
        {
            for (const auto& [name, font] : gameEngine.Assets().GetFonts())
            {
                ImGui::PushID(name.c_str());
                ImGui::TextUnformatted(name.c_str());
                ImGui::Image(FontPreview(name, font), sf::Vector2f(220.f, 52.f));
                ImGui::Separator();
                ImGui::PopID();
            }
            ImGui::EndTabItem();
        }
        if (ImGui::BeginTabItem("Entities"))
        {
            auto& transforms = world.GetStorage<TransformComponent>();
            auto& sprites = world.GetStorage<SpriteComponent>();
            auto& velocities = world.GetStorage<VelocityComponent>();
            auto& boxes = world.GetStorage<BoundingBoxComponent>();
            auto& circles = world.GetStorage<CircleColliderComponent>();
            auto& animators = world.GetStorage<AnimatorComponent>();
            auto& animationStates = world.GetStorage<AnimationStateComponent>();
            auto& players = world.GetStorage<PlayerTag>();
            auto& tiles = world.GetStorage<TileTag>();
            auto& bricks = world.GetStorage<BrickTag>();
            auto& decorations = world.GetStorage<DecorTag>();
            auto& finishes = world.GetStorage<FinishTag>();
            auto& bullets = world.GetStorage<BulletTag>();
            auto& destroyAfterAnimation = world.GetStorage<DestroyAfterAnimationTag>();
            auto& defaultCameras = world.GetStorage<DefaultCameraTag>();
            auto& followCameras = world.GetStorage<FollowXCameraTag>();

            const auto entities = world.AliveEntities();
            ImGui::Text("Alive entities: %zu", entities.size());
            ImGui::Separator();

            for (const int entity : entities)
            {
                std::vector<const char*> components;
                if (transforms.Has(entity)) components.push_back("Transform");
                if (sprites.Has(entity)) components.push_back("Sprite");
                if (velocities.Has(entity)) components.push_back("Velocity");
                if (boxes.Has(entity)) components.push_back("Box");
                if (circles.Has(entity)) components.push_back("Circle");
                if (animators.Has(entity)) components.push_back("Animator");
                if (animationStates.Has(entity)) components.push_back("AnimationState");
                if (players.Has(entity)) components.push_back("Player");
                if (tiles.Has(entity)) components.push_back("Tile");
                if (bricks.Has(entity)) components.push_back("Brick");
                if (decorations.Has(entity)) components.push_back("Decor");
                if (finishes.Has(entity)) components.push_back("Finish");
                if (bullets.Has(entity)) components.push_back("Bullet");
                if (destroyAfterAnimation.Has(entity)) components.push_back("DestroyAfterAnimation");
                if (defaultCameras.Has(entity)) components.push_back("DefaultCamera");
                if (followCameras.Has(entity)) components.push_back("FollowXCamera");

                std::ostringstream label;
                label << "Entity " << entity;
                if (ImGui::TreeNode(label.str().c_str()))
                {
                    for (const auto* component : components)
                        ImGui::BulletText("%s", component);
                    ImGui::TreePop();
                }
            }
            ImGui::EndTabItem();
        }
        ImGui::EndTabBar();
    }
    ImGui::End();
}
