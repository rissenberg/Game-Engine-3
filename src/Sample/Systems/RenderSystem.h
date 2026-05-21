#ifndef RENDER_SYSTEM_H
#define RENDER_SYSTEM_H

#include "../../Ecs/Systems/ISystem.h"
#include "../Components/GameSystemsContext.h"

class RenderSystem final : public ISystem
{
    GameSystemsContext& _context;

    void DrawTextures();
    void DrawColliders();
    void DrawGrid();
    void DrawHud();
    void DrawDebugWindow();

public:
    RenderSystem(World& world, GameSystemsContext& context);

    void OnInit() override;
    void OnUpdate() override;
    void Render();
};

#endif //RENDER_SYSTEM_H
