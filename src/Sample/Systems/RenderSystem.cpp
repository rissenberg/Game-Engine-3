#include "RenderSystem.h"

#include <cmath>
#include <iomanip>
#include <sstream>
#include <vector>

#include <imgui-SFML.h>
#include <imgui.h>

#include "../../Game/AssetNames.h"
#include "../../Game/Components.h"
#include "../Utils/RenderUtils.h"

RenderSystem::RenderSystem(World& world, GameSystemsContext& context)
    : ISystem(world),
      _context(context)
{
}

void RenderSystem::OnInit()
{
}

void RenderSystem::OnUpdate()
{
}

void RenderSystem::Render()
{
    auto& window = *_context.Window;
    window.clear(sf::Color(100, 100, 255));
    window.setView(*_context.WorldView);

    if (*_context.CurrentRenderMode == RenderMode::Textures)
        DrawTextures();
    else if (*_context.CurrentRenderMode == RenderMode::Colliders)
        DrawColliders();
    else
    {
        DrawTextures();
        DrawGrid();
    }

    window.setView(*_context.UiView);
    DrawHud();
    DrawDebugWindow();
}

void RenderSystem::DrawTextures()
{
    auto& window = *_context.Window;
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

void RenderSystem::DrawColliders()
{
    auto& window = *_context.Window;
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

void RenderSystem::DrawGrid()
{
    auto& window = *_context.Window;
    const float left = _context.WorldView->getCenter().x - _context.WindowWidth / 2.f;
    const float right = _context.WorldView->getCenter().x + _context.WindowWidth / 2.f;

    sf::VertexArray lines(sf::PrimitiveType::Lines);
    for (float x = std::floor(left / _context.TileSize) * _context.TileSize; x <= right; x += _context.TileSize)
    {
        lines.append({{x, 0.f}, sf::Color(255, 255, 255, 80)});
        lines.append({{x, _context.WindowHeight}, sf::Color(255, 255, 255, 80)});
    }
    for (float y = 0.f; y <= _context.WindowHeight; y += _context.TileSize)
    {
        lines.append({{left, y}, sf::Color(255, 255, 255, 80)});
        lines.append({{right, y}, sf::Color(255, 255, 255, 80)});
    }
    window.draw(lines);
}

void RenderSystem::DrawHud()
{
    std::ostringstream text;
    text << "Time: " << std::fixed << std::setprecision(2) << *_context.ElapsedTime << "s";
    if (*_context.Paused)
        text << "  PAUSE";

    sf::Text hud(_context.Assets->GetFont(Assets::BaseFont));
    hud.setString(text.str());
    hud.setCharacterSize(24);
    hud.setFillColor(sf::Color::White);
    hud.setOutlineColor(sf::Color::Black);
    hud.setOutlineThickness(2.f);
    hud.setPosition({20.f, 16.f});
    _context.Window->draw(hud);
}

void RenderSystem::DrawDebugWindow()
{
    ImGui::Begin("Render");
    int mode = static_cast<int>(*_context.CurrentRenderMode);
    ImGui::RadioButton("Textures", &mode, 0);
    ImGui::RadioButton("Colliders", &mode, 1);
    ImGui::RadioButton("Grid", &mode, 2);
    *_context.CurrentRenderMode = static_cast<RenderMode>(mode);

    if (ImGui::BeginTabBar("AssetsTabs"))
    {
        if (ImGui::BeginTabItem("Textures"))
        {
            for (const auto& [name, texture] : _context.Assets->GetTextures())
            {
                ImGui::PushID(name.c_str());
                ImGui::TextUnformatted(name.c_str());
                ImGui::Image(
                    texture,
                    RenderUtils::PreviewSize(texture.getSize()),
                    sf::Color::White,
                    sf::Color(255, 255, 255, 80));
                ImGui::Separator();
                ImGui::PopID();
            }
            ImGui::EndTabItem();
        }
        if (ImGui::BeginTabItem("Animations"))
        {
            for (const auto& [name, animation] : _context.Assets->GetAnimations())
            {
                ImGui::PushID(name.c_str());
                ImGui::Text("%s (%zu frames)", name.c_str(), animation.FrameCount());

                sf::Sprite sprite(animation.GetTexture());
                sprite.setTextureRect(animation.FrameRect(RenderUtils::PreviewFrame(animation)));
                ImGui::Image(
                    sprite,
                    RenderUtils::PreviewSize(animation.Size()),
                    sf::Color::White,
                    sf::Color(255, 255, 255, 80));

                ImGui::Separator();
                ImGui::PopID();
            }
            ImGui::EndTabItem();
        }
        if (ImGui::BeginTabItem("Fonts"))
        {
            for (const auto& [name, font] : _context.Assets->GetFonts())
            {
                ImGui::PushID(name.c_str());
                ImGui::TextUnformatted(name.c_str());
                ImGui::Image(RenderUtils::FontPreview(name, font), sf::Vector2f(220.f, 52.f));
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
