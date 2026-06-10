#pragma once
#include <cstddef>

namespace Const {
    constexpr unsigned WindowWidth = 1000;
    constexpr unsigned WindowHeight = 720;
    constexpr unsigned FrameRateLimit = 120;

    constexpr float PaddleY = 660.f;
    constexpr float PaddleSpeed = 620.f;
    constexpr float DefaultPaddleWidth = 150.f;
    constexpr float PaddleHeight = 22.f;
    constexpr float MinPaddleWidth = 70.f;
    constexpr float MaxPaddleWidth = 260.f;
    constexpr float PaddleGrowFactor = 1.35f;
    constexpr float PaddleShrinkFactor = 0.75f;
    constexpr float PaddleMissShrinkFactor = 0.9f;

    constexpr float BallRadius = 10.f;
    constexpr float DefaultBallSpeed = 360.f;
    constexpr float MaxBallSpeed = 760.f;
    constexpr float MinBallSpeed = 220.f;
    constexpr float BonusBallSpeedUpFactor = 1.2f;
    constexpr float BonusBallSlowDownFactor = 0.8f;
    constexpr float BlockSpeedUpFactor = 1.15f;
    constexpr float BallRemoveOffset = 80.f;

    constexpr float BlockWidth = 86.f;
    constexpr float BlockHeight = 28.f;
    constexpr float BlockGap = 8.f;
    constexpr int BlockRows = 6;
    constexpr int BlockCols = 10;
    constexpr int HealthBlockHealth = 3;
    constexpr int UnbreakableBlockHealth = 1;
    constexpr int ScorePerBlockHit = 1;

    constexpr float BonusSize = 22.f;
    constexpr float BonusFallSpeed = 170.f;
    constexpr float BonusRemoveOffset = 40.f;
    constexpr std::size_t BonusVariantsCount = 8;

    constexpr float LevelStartY = 70.f;
    constexpr float BallStartOffsetY = 35.f;
    constexpr float BallPaddleOffsetY = 2.f;
    constexpr float NewBallOffsetMultiplier = 2.5f;
    constexpr float BottomWallHeight = 5.f;
    constexpr float BottomWallOffset = 8.f;

    constexpr unsigned InfoTextCharacterSize = 20;
    constexpr float InfoTextX = 12.f;
    constexpr float InfoTextBottomOffset = 32.f;

    constexpr int MissScorePenalty = 1;
}
