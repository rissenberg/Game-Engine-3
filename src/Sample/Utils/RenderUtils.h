#ifndef RENDER_UTILS_H
#define RENDER_UTILS_H

#include <string>

#include <SFML/Graphics/Font.hpp>
#include <SFML/Graphics/RenderTexture.hpp>
#include <SFML/System/Vector2.hpp>

#include "../../GameEngine/Assets/Animation.h"

namespace RenderUtils
{
    sf::Vector2f PreviewSize(sf::Vector2i size);
    sf::Vector2f PreviewSize(sf::Vector2u size);
    size_t PreviewFrame(const Animation& animation);
    sf::RenderTexture& FontPreview(const std::string& name, const sf::Font& font);
}

#endif //RENDER_UTILS_H
