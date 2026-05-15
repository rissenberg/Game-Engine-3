#ifndef ASSETNAMES_H
#define ASSETNAMES_H

#include <string>

namespace Assets
{
    inline const std::string BaseFont = "BaseFont";

    inline const std::string PlayerRunTexture = "TexRun";
    inline const std::string PlayerIdleTexture = "TexIdle";
    inline const std::string PlayerJumpTexture = "TexJump";
    inline const std::string PlayerShootIdleTexture = "TexShootIdle";
    inline const std::string PlayerShootRunTexture = "TexShootRun";
    inline const std::string ExplosionTexture = "TexExplosion";

    inline const std::string PlayerRun = "RunAnim";
    inline const std::string PlayerIdle = "IdleAnim";
    inline const std::string PlayerJump = "JumpAnim";
    inline const std::string PlayerShootIdle = "ShootIdleAnim";
    inline const std::string PlayerShootRun = "ShootRunAnim";
    inline const std::string Explosion = "ExplosionAnim";

    inline const std::string Tile = "Tile";
    inline const std::string TileAlt = "Tile1";
    inline const std::string Bullet = "Bullet";
    inline const std::string Brick = "Brick Tile";
    inline const std::string Question = "Question Tile";
    inline const std::string QuestionInactive = "Question Inactive Tile";
    inline const std::string Finish = "Finish";
    inline const std::string PipeLeft = "Pipe L";
    inline const std::string PipeRight = "Pipe R";
    inline const std::string PipeUpLeft = "Pipe Up L";
    inline const std::string PipeUpRight = "Pipe Up R";
    inline const std::string HillBig = "Hill Big";
    inline const std::string HillSmall = "Hill Small";
    inline const std::string Cloud = "Cloud";
}

namespace Objects
{
    inline const std::string Player = "Player";
    inline const std::string Brick = "Brick";
    inline const std::string Finish = "Finish";
    inline const std::string Tile = "Tile";
    inline const std::string PipeLeft = "PipeLeft";
    inline const std::string PipeRight = "PipeRight";
    inline const std::string PipeUpLeft = "PipeUpLeft";
    inline const std::string PipeUpRight = "PipeUpRight";
    inline const std::string HillBig = "HillBig";
    inline const std::string HillSmall = "HillSmall";
    inline const std::string Cloud = "Cloud";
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
