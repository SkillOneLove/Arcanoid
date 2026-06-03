#pragma once
#include <SFML/Graphics.hpp>

enum class BonusType {
    PaddleGrow,
    PaddleShrink,
    BallSpeedUp,
    BallSlowDown,
    StickyPaddle,
    OneTimeBottom,
    RandomTrajectory,
    SecondBall
};

class Bonus {
public:
    Bonus(sf::Vector2f position, BonusType type);

    void update(float dt);
    void draw(sf::RenderWindow& window) const;

    BonusType getType() const;
    sf::FloatRect getBounds() const;
    bool isAlive() const;
    void kill();

private:
    sf::RectangleShape shape;
    BonusType type;
    bool alive = true;
};
