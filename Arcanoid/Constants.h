#pragma once

namespace Const {
    constexpr unsigned WindowWidth = 1000;
    constexpr unsigned WindowHeight = 720;

    constexpr float PaddleY = 660.f;
    constexpr float PaddleSpeed = 620.f;
    constexpr float DefaultPaddleWidth = 150.f;
    constexpr float PaddleHeight = 22.f;

    constexpr float BallRadius = 10.f;
    constexpr float DefaultBallSpeed = 360.f;
    constexpr float MaxBallSpeed = 760.f;
    constexpr float MinBallSpeed = 220.f;

    constexpr float BlockWidth = 86.f;
    constexpr float BlockHeight = 28.f;
    constexpr float BlockGap = 8.f;
    constexpr int BlockRows = 6;
    constexpr int BlockCols = 10;

    constexpr float BonusSize = 22.f;
    constexpr float BonusFallSpeed = 170.f;

    constexpr int MovingBlockHealth = 3;
}
