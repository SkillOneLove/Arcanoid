#pragma once
#include <SFML/Graphics.hpp>

class Paddle;

class Ball {
public:
    Ball(sf::Vector2f position, sf::Vector2f velocity);

    void update(float dt);
    void draw(sf::RenderWindow& window) const;
    void resetOnPaddle(const Paddle& paddle);
    void launch();
    void reflectX();
    void reflectY();
    void multiplySpeed(float factor);
    void randomizeDirection();

    bool isStuck() const;
    void setStuck(bool value);
    void setPosition(sf::Vector2f position);
    void setVelocity(sf::Vector2f velocity);

    sf::Vector2f getPosition() const;
    sf::Vector2f getVelocity() const;
    sf::FloatRect getBounds() const;
    float getRadius() const;

private:
    sf::CircleShape shape;
    sf::Vector2f velocity;
    bool stuckToPaddle = true;

    void normalizeVelocity(float speed);
};
