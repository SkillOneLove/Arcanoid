#pragma once
#include <SFML/Graphics.hpp>

class Paddle {
public:
    Paddle();

    void update(float dt);
    void draw(sf::RenderWindow& window) const;
    void changeWidth(float factor);
    void reset();

    void setSticky(bool value);
    bool isSticky() const;

    sf::Vector2f getPosition() const;
    sf::FloatRect getBounds() const;

private:
    sf::RectangleShape shape;
    bool sticky = false;
};
