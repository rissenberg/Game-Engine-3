#ifndef ANIMATION_SYSTEM_H
#define ANIMATION_SYSTEM_H

#include "../../Ecs/Systems/ISystem.h"

class AnimationSystem final : public ISystem
{
public:
    explicit AnimationSystem(World& world);

    void OnInit() override;
    void OnUpdate() override;
};

#endif //ANIMATION_SYSTEM_H
