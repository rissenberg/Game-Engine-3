#include "AnimationSystem.h"

#include <vector>

#include "../../Game/Components.h"

AnimationSystem::AnimationSystem(World& world)
    : ISystem(world)
{
}

void AnimationSystem::OnInit()
{
}

void AnimationSystem::OnUpdate()
{
    auto& states = world.GetStorage<AnimationStateComponent>();
    auto& animators = world.GetStorage<AnimatorComponent>();
    auto& sprites = world.GetStorage<SpriteComponent>();
    auto& destroyAfterAnimation = world.GetStorage<DestroyAfterAnimationTag>();

    std::vector<int> entitiesToRemove;
    for (const int entity : states.Entities())
    {
        auto& state = states.Get(entity);
        if (state.Finished)
        {
            if (destroyAfterAnimation.Has(entity))
                entitiesToRemove.push_back(entity);
            continue;
        }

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
                {
                    state.Frame = animation.FrameCount() - 1;
                    state.Finished = true;
                }
            }
        }
    }

    for (const int entity : entitiesToRemove)
    {
        if (world.IsEntityAlive(entity))
            world.RemoveEntity(entity);
    }
}
