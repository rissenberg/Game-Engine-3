#ifndef MOVEMENTCOMPONENT_H
#define MOVEMENTCOMPONENT_H

#include <SFML/System/Vector2.hpp>

struct MovementComponent
{
    float Speed;
    sf::Vector2f Direction;

    MovementComponent() : Speed(0.f), Direction(0.f, 0.f) {}
    MovementComponent(const float speed, const sf::Vector2f direction)
        : Speed(speed), Direction(direction) {}
};

#endif //MOVEMENTCOMPONENT_H
