#ifndef POSITIONCOMPONENT_H
#define POSITIONCOMPONENT_H

struct PositionComponent
{
    float X;
    float Y;

    PositionComponent() : X(0.f), Y(0.f) {}
    PositionComponent(const float x, const float y) : X(x), Y(y) {}
};

#endif //POSITIONCOMPONENT_H
