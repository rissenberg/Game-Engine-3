#ifndef ANIMATION_H
#define ANIMATION_H

#include "SFML/Graphics/Rect.hpp"
#include "SFML/Graphics/Texture.hpp"

class Animation {
    const sf::Texture& _texture;
    size_t _frameCount;
    size_t _frameDuration;

    sf::Vector2i _size;

public:
    Animation(const sf::Texture& texture, const size_t frameCount, const size_t frameDuration);

    Animation(const Animation& other);

    Animation(Animation&& other) noexcept;

    const sf::Texture& GetTexture() const { return _texture; }
    size_t FrameCount() const { return _frameCount; }
    size_t FrameDuration() const { return _frameDuration; }
    const sf::Vector2i& Size() const { return _size; }
    sf::IntRect FrameRect(size_t frame) const;
};

#endif //ANIMATION_H
