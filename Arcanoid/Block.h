#pragma once
#include <SFML/Graphics.hpp>
#include <optional>
#include "Bonus.h"

enum class BlockType {
    Unbreakable,
    Normal,
    WithBonus,
    SpeedUp,
    Health
};

class Block {
public:
    Block(sf::Vector2f position, BlockType type, int health = 1, std::optional<BonusType> bonus = std::nullopt);

    void draw(sf::RenderWindow& window) const;
    bool hit();
    bool isDestroyed() const;
    bool isUnbreakable() const;
    bool isSpeedUp() const;
    bool hasBonus() const;
    std::optional<BonusType> extractBonus();
    sf::Vector2f getCenter() const;
    sf::FloatRect getBounds() const;

private:
    sf::RectangleShape shape;
    BlockType type;
    int health;
    std::optional<BonusType> bonus;
    bool destroyed = false;

    void updateColor();
};
