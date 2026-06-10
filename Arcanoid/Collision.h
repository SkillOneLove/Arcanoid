#pragma once
#include <SFML/Graphics.hpp>

class Ball;
class Block;
class Paddle;

enum class CollisionSide {
    None,
    LeftRight,
    TopBottom
};

bool intersects(const sf::FloatRect& a, const sf::FloatRect& b);
CollisionSide collideBallWithRect(Ball& ball, const sf::FloatRect& rect);
void bounceBallFromPaddle(Ball& ball, const Paddle& paddle);
