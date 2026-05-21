#include "GameScene.h"

#include <fstream>

#include "../../../GameEngine/GameEngine.h"
#include "../../../Sample/Systems/RenderSystem.h"
#include "../../AssetNames.h"
#include "../Menu/MenuScene.h"

void GameScene::Update(const float delta)
{
    const bool backPressed = actionMap[Actions::Back]->Type() == Start;
    const bool pausePressed = actionMap[Actions::TogglePause]->Type() == Start;

    if (backPressed && !_backWasPressed)
    {
        gameEngine.LoadScene<MenuScene>(gameEngine);
        return;
    }

    if (pausePressed && !_pauseWasPressed)
        _paused = !_paused;

    _backWasPressed = backPressed;
    _pauseWasPressed = pausePressed;

    if (!_paused)
    {
        _elapsedTime += delta;
        _systemsContext.Delta = delta;
        systemsManager.Update();
    }
}

void GameScene::Render()
{
    _renderSystem->Render();
}

void GameScene::SaveBestTime() const
{
    float best = 0.f;
    {
        std::ifstream file("best_time.txt");
        file >> best;
    }

    if (best <= 0.f || _elapsedTime < best)
    {
        std::ofstream file("best_time.txt");
        file << _elapsedTime;
    }
}
