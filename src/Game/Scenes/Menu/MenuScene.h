#ifndef MENUSCENE_H
#define MENUSCENE_H

#include "../../../GameEngine/Scene.h"

class MenuScene final : public Scene
{
    sf::Text _title;
    sf::Text _playText;
    sf::Text _exitText;
    sf::Text _bestTimeText;
    sf::RectangleShape _playButton;
    sf::RectangleShape _exitButton;
    sf::Vector2i _mousePosition {};

    bool IsHovered(const sf::RectangleShape& button) const;
    float LoadBestTime() const;

public:
    explicit MenuScene(GameEngine& gameEngine);

    void Init() override;
    void Update(float delta) override;
    void Render() override;
};

#endif //MENUSCENE_H
