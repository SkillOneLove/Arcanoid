#pragma once
#include <SFML/Graphics.hpp>
#include <memory>
#include <vector>
#include "Paddle.h"
#include "Ball.h"
#include "Block.h"
#include "Bonus.h"

class Game {
public:
    Game();
    void run();

    void addScore(int delta);
    void spawnBonus(std::unique_ptr<Bonus> bonus);

    void growPaddle();
    void shrinkPaddle();
    void speedUpBalls();
    void slowDownBalls();
    void makePaddleSticky();
    void enableOneTimeBottom();
    void randomizeBalls();
    void addSecondBall();

private:
    sf::RenderWindow window;
    sf::Font font;
    sf::Text infoText;

    Paddle paddle;
    std::vector<Ball> balls;
    std::vector<std::unique_ptr<Block>> blocks;
    std::vector<std::unique_ptr<Bonus>> bonuses;

    int score = 0;
    int misses = 0;
    bool oneTimeBottom = false;
    bool paused = false;

    void processEvents();
    void update(float dt);
    void draw();

    void createLevel();
    void restartGame();
    void updateBalls(float dt);
    void updateBonuses(float dt);
    void handleBallWalls(Ball& ball);
    void handleBallPaddle(Ball& ball);
    void handleBallBlocks(Ball& ball);
    void handleBallBallCollisions();
    void removeDeadObjects();
    void resetAfterMiss();
    void updateText();
};
