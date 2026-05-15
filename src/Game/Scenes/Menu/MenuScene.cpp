#include "MenuScene.h"

#include <fstream>
#include <iomanip>
#include <sstream>

#include "../../../GameEngine/GameEngine.h"
#include "../../AssetNames.h"
#include "../Game/GameScene.h"

MenuScene::MenuScene(GameEngine& gameEngine)
    : Scene(gameEngine),
      _title(gameEngine.Assets().GetFont(Assets::BaseFont)),
      _playText(gameEngine.Assets().GetFont(Assets::BaseFont)),
      _exitText(gameEngine.Assets().GetFont(Assets::BaseFont)),
      _bestTimeText(gameEngine.Assets().GetFont(Assets::BaseFont))
{
}

bool MenuScene::IsHovered(const sf::RectangleShape& button) const
{
    return button.getGlobalBounds().contains(sf::Vector2f(_mousePosition));
}

float MenuScene::LoadBestTime() const
{
    std::ifstream file("best_time.txt");
    float best = 0.f;
    file >> best;
    return best;
}

void MenuScene::Init()
{
    RegisterAction(sf::Mouse::Button::Left, Actions::MouseClick);
    RegisterAction(MouseMove::Move, Actions::MouseMove);

    const auto size = gameEngine.Window().getSize();
    gameEngine.Window().setView(sf::View(sf::FloatRect({0.f, 0.f},
        {static_cast<float>(size.x), static_cast<float>(size.y)})));

    _title.setString("MEGA MARIO");
    _title.setCharacterSize(72);
    _title.setFillColor(sf::Color(255, 230, 90));
    _title.setOutlineColor(sf::Color::Black);
    _title.setOutlineThickness(3.f);
    _title.setPosition({380.f, 110.f});

    _playButton.setSize({320.f, 92.f});
    _playButton.setOrigin(_playButton.getSize() / 2.f);
    _playButton.setPosition({640.f, 340.f});

    _exitButton.setSize({320.f, 92.f});
    _exitButton.setOrigin(_exitButton.getSize() / 2.f);
    _exitButton.setPosition({640.f, 470.f});

    _playText.setString("Play");
    _playText.setCharacterSize(46);
    _playText.setFillColor(sf::Color::White);
    _playText.setPosition({585.f, 308.f});

    _exitText.setString("Exit");
    _exitText.setCharacterSize(46);
    _exitText.setFillColor(sf::Color::White);
    _exitText.setPosition({590.f, 438.f});

    std::ostringstream bestText;
    const float best = LoadBestTime();
    bestText << "Best time: ";
    if (best > 0.f)
        bestText << std::fixed << std::setprecision(2) << best << "s";
    else
        bestText << "--";
    _bestTimeText.setString(bestText.str());
    _bestTimeText.setCharacterSize(28);
    _bestTimeText.setFillColor(sf::Color::White);
    _bestTimeText.setPosition({32.f, 32.f});
}

void MenuScene::Update(float)
{
    if (const auto action = actionMap[Actions::MouseMove]; action->Type() == Start)
        _mousePosition = action->Value2();

    _playButton.setFillColor(IsHovered(_playButton) ? sf::Color(80, 160, 255) : sf::Color(45, 95, 190));
    _exitButton.setFillColor(IsHovered(_exitButton) ? sf::Color(220, 90, 80) : sf::Color(165, 55, 50));

    if (const auto action = actionMap[Actions::MouseClick]; action->Type() == Start)
    {
        if (IsHovered(_playButton))
            gameEngine.LoadScene<GameScene>(gameEngine);
        else if (IsHovered(_exitButton))
            gameEngine.Quit();
    }
}

void MenuScene::Render()
{
    auto& window = gameEngine.Window();
    window.clear(sf::Color(22, 24, 34));

    sf::RectangleShape ground({1280.f, 110.f});
    ground.setPosition({0.f, 658.f});
    ground.setFillColor(sf::Color(82, 148, 64));
    window.draw(ground);

    window.draw(_title);
    window.draw(_bestTimeText);
    window.draw(_playButton);
    window.draw(_exitButton);
    window.draw(_playText);
    window.draw(_exitText);
}
