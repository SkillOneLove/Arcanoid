#pragma once
#include <SFML/Graphics.hpp>
#include <memory>
#include "Bonus.h"

class Ball;
class Game;

class Block {
public:
    Block(sf::Vector2f position, sf::Color color, int health = 1);
    virtual ~Block() = default;

    void draw(sf::RenderWindow& window) const;
    virtual void hit(Ball& ball, Game& game);
    bool isDestroyed() const;
    virtual bool isLevelTarget() const;
    sf::Vector2f getCenter() const;
    sf::FloatRect getBounds() const;

protected:
    sf::RectangleShape shape;
    int health;
    bool destroyed = false;

    virtual void onHit(Ball& ball, Game& game);
    virtual void onDestroyed(Game& game);
    virtual void updateAppearance();
};

std::unique_ptr<Block> createBlockForCell(int row, int col, sf::Vector2f position);
