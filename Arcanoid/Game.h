#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include "Paddle.h"
#include "Ball.h"
#include "Block.h"
#include "Bonus.h"

class Game {
public:
    Game();
    void run();

private:
    sf::RenderWindow window;
    sf::Font font;
    sf::Text infoText;

    Paddle paddle;
    std::vector<Ball> balls;
    std::vector<Block> blocks;
    std::vector<Bonus> bonuses;

    int score = 0;
    int misses = 0;
    bool oneTimeBottom = false;
    bool paused = false;

    void processEvents();
    void update(float dt);
    void draw();

    void createLevel();
    void updateBalls(float dt);
    void updateBonuses(float dt);
    void handleBallWalls(Ball& ball);
    void handleBallPaddle(Ball& ball);
    void handleBallBlocks(Ball& ball);
    void handleBallBallCollisions();
    void applyBonus(BonusType type);
    void addSecondBall();
    void removeDeadObjects();
    void resetAfterMiss();
    void updateText();
};
