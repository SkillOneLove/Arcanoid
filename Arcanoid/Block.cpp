#include "Block.h"
#include "Constants.h"

Block::Block(sf::Vector2f position, BlockType type, int health, std::optional<BonusType> bonus)
    : type(type), health(health), bonus(bonus) {
    shape.setSize({Const::BlockWidth, Const::BlockHeight});
    shape.setOrigin(Const::BlockWidth / 2.f, Const::BlockHeight / 2.f);
    shape.setPosition(position);
    updateColor();
}

void Block::draw(sf::RenderWindow& window) const {
    if (!destroyed) window.draw(shape);
}

bool Block::hit() {
    if (destroyed) return false;
    if (type == BlockType::Unbreakable) return false;

    --health;
    if (health <= 0) destroyed = true;
    else updateColor();

    return true; // true = игрок получает +1 очко за попадание
}

bool Block::isDestroyed() const { return destroyed; }
bool Block::isUnbreakable() const { return type == BlockType::Unbreakable; }
bool Block::isSpeedUp() const { return type == BlockType::SpeedUp; }
bool Block::hasBonus() const { return bonus.has_value(); }

std::optional<BonusType> Block::extractBonus() {
    auto result = bonus;
    bonus.reset();
    return result;
}

sf::Vector2f Block::getCenter() const { return shape.getPosition(); }
sf::FloatRect Block::getBounds() const { return shape.getGlobalBounds(); }

void Block::updateColor() {
    switch (type) {
        case BlockType::Unbreakable: shape.setFillColor(sf::Color(110, 110, 110)); break;
        case BlockType::Normal: shape.setFillColor(sf::Color(90, 200, 120)); break;
        case BlockType::WithBonus: shape.setFillColor(sf::Color(90, 130, 250)); break;
        case BlockType::SpeedUp: shape.setFillColor(sf::Color(255, 170, 70)); break;
        case BlockType::Health:
            if (health >= 3) shape.setFillColor(sf::Color(220, 80, 80));
            else if (health == 2) shape.setFillColor(sf::Color(220, 150, 80));
            else shape.setFillColor(sf::Color(220, 220, 80));
            break;
    }
}
