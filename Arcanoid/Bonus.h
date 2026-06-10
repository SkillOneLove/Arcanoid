#pragma once
#include <SFML/Graphics.hpp>
#include <memory>

class Game;

class Bonus {
public:
    Bonus(sf::Vector2f position, sf::Color color);
    virtual ~Bonus() = default;

    void update(float dt);
    void draw(sf::RenderWindow& window) const;
    virtual void activate(Game& game) = 0;

    sf::FloatRect getBounds() const;
    bool isAlive() const;
    void kill();

private:
    sf::RectangleShape shape;
    bool alive = true;
};

using BonusFactory = std::unique_ptr<Bonus> (*)(sf::Vector2f position);

BonusFactory randomBonusFactory();
std::unique_ptr<Bonus> makeRandomBonus(sf::Vector2f position);
