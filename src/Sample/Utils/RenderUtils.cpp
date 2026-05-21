#include "RenderUtils.h"

#include <algorithm>
#include <unordered_map>

#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/Graphics/Text.hpp>

#include <imgui.h>

namespace RenderUtils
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
