#include "Animation.h"

#include <algorithm>

Animation::Animation(const sf::Texture& texture, const size_t frameCount, const size_t frameDuration)
    : _texture(texture),
      _frameCount(frameCount),
      _frameDuration(frameDuration)
{
    const auto textureSize = _texture.getSize();
    _size = sf::Vector2i(static_cast<int>(textureSize.x / std::max<size_t>(1, frameCount)),
        static_cast<int>(textureSize.y));
}

Animation::Animation(const Animation& other)
    : _texture(other._texture),
      _frameCount(other._frameCount),
      _frameDuration(other._frameDuration),
      _size(other._size)
{
}

Animation::Animation(Animation&& other) noexcept
    : _texture(other._texture),
      _frameCount(other._frameCount),
      _frameDuration(other._frameDuration),
      _size(other._size)
{
}

sf::IntRect Animation::FrameRect(const size_t frame) const
{
    const int clampedFrame = static_cast<int>(frame % std::max<size_t>(1, _frameCount));
    return sf::IntRect({clampedFrame * _size.x, 0}, {_size.x, _size.y});
}
