#ifndef ASSETNAMES_H
#define ASSETNAMES_H

#include <string>

namespace Assets
{
    inline const std::string BaseFont = "BaseFont";
    inline const std::string PlayerRun = "RunAnim";
    inline const std::string Tile = "Tile";
    inline const std::string TileAlt = "Tile1";
    inline const std::string Brick = "Brick Tile";
    inline const std::string Question = "Question Tile";
    inline const std::string QuestionInactive = "Question Inactive Tile";
    inline const std::string Finish = "Finish";
    inline const std::string PipeLeft = "Pipe L";
    inline const std::string PipeRight = "Pipe R";
}

namespace Actions
{
    inline const std::string MoveLeft = "MoveLeft";
    inline const std::string MoveRight = "MoveRight";
    inline const std::string Jump = "Jump";
    inline const std::string Shoot = "Shoot";
    inline const std::string Back = "Back";
    inline const std::string TogglePause = "TogglePause";
    inline const std::string MouseClick = "MouseClick";
    inline const std::string MouseMove = "MouseMove";
}

#endif //ASSETNAMES_H
