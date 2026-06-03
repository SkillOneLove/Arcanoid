#include "Bonus.h"
#include "Constants.h"

namespace {
    sf::Color colorFor(BonusType type) {
        switch (type) {
            case BonusType::PaddleGrow: return sf::Color(80, 220, 120);
            case BonusType::PaddleShrink: return sf::Color(220, 80, 80);
            case BonusType::BallSpeedUp: return sf::Color(255, 190, 60);
            case BonusType::BallSlowDown: return sf::Color(80, 220, 220);
            case BonusType::StickyPaddle: return sf::Color(180, 90, 255);
            case BonusType::OneTimeBottom: return sf::Color(255, 255, 90);
            case BonusType::RandomTrajectory: return sf::Color(255, 120, 210);
            case BonusType::SecondBall: return sf::Color(230, 230, 230);
        }
        return sf::Color::White;
    }
}

Bonus::Bonus(sf::Vector2f position, BonusType type) : type(type) {
    shape.setSize({Const::BonusSize, Const::BonusSize});
    shape.setOrigin(Const::BonusSize / 2.f, Const::BonusSize / 2.f);
    shape.setPosition(position);
    shape.setFillColor(colorFor(type));
}

void Bonus::update(float dt) {
    shape.move(0.f, Const::BonusFallSpeed * dt);
    if (shape.getPosition().y > Const::WindowHeight + 40.f) alive = false;
}

void Bonus::draw(sf::RenderWindow& window) const { window.draw(shape); }
BonusType Bonus::getType() const { return type; }
sf::FloatRect Bonus::getBounds() const { return shape.getGlobalBounds(); }
bool Bonus::isAlive() const { return alive; }
void Bonus::kill() { alive = false; }
