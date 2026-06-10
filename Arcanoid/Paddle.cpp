#include "Paddle.h"
#include "Constants.h"
#include <algorithm>

Paddle::Paddle() {
    shape.setSize({Const::DefaultPaddleWidth, Const::PaddleHeight});
    shape.setOrigin(shape.getSize().x / 2.f, shape.getSize().y / 2.f);
    shape.setPosition(Const::WindowWidth / 2.f, Const::PaddleY);
    shape.setFillColor(sf::Color(80, 180, 255));
}

void Paddle::update(float dt) {
    float dx = 0.f;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::A) || sf::Keyboard::isKeyPressed(sf::Keyboard::Left)) dx -= Const::PaddleSpeed;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::D) || sf::Keyboard::isKeyPressed(sf::Keyboard::Right)) dx += Const::PaddleSpeed;

    shape.move(dx * dt, 0.f);
    auto b = shape.getGlobalBounds();
    if (b.left < 0.f) shape.move(-b.left, 0.f);
    if (b.left + b.width > Const::WindowWidth) shape.move(Const::WindowWidth - (b.left + b.width), 0.f);
}

void Paddle::draw(sf::RenderWindow& window) const {
    window.draw(shape);
}

void Paddle::changeWidth(float factor) {
    float newWidth = std::clamp(shape.getSize().x * factor, Const::MinPaddleWidth, Const::MaxPaddleWidth);
    shape.setSize({newWidth, Const::PaddleHeight});
    shape.setOrigin(newWidth / 2.f, Const::PaddleHeight / 2.f);
}

void Paddle::reset() {
    shape.setSize({Const::DefaultPaddleWidth, Const::PaddleHeight});
    shape.setOrigin(shape.getSize().x / 2.f, shape.getSize().y / 2.f);
    shape.setPosition(Const::WindowWidth / 2.f, Const::PaddleY);
    sticky = false;
    shape.setFillColor(sf::Color(80, 180, 255));
}

void Paddle::setSticky(bool value) {
    sticky = value;
    shape.setFillColor(sticky ? sf::Color(160, 100, 255) : sf::Color(80, 180, 255));
}

bool Paddle::isSticky() const { return sticky; }
sf::Vector2f Paddle::getPosition() const { return shape.getPosition(); }
sf::FloatRect Paddle::getBounds() const { return shape.getGlobalBounds(); }
