#include "Ball.h"
#include "Paddle.h"
#include "Constants.h"
#include <algorithm>
#include <cmath>
#include <random>

namespace {
    float length(sf::Vector2f v) {
        return std::sqrt(v.x * v.x + v.y * v.y);
    }
}

Ball::Ball(sf::Vector2f position, sf::Vector2f velocity) : velocity(velocity) {
    shape.setRadius(Const::BallRadius);
    shape.setOrigin(Const::BallRadius, Const::BallRadius);
    shape.setPosition(position);
    shape.setFillColor(sf::Color(240, 240, 240));
}

void Ball::update(float dt) {
    if (!stuckToPaddle) {
        shape.move(velocity * dt);
    }
}

void Ball::draw(sf::RenderWindow& window) const {
    window.draw(shape);
}

void Ball::resetOnPaddle(const Paddle& paddle) {
    stuckToPaddle = true;
    velocity = {Const::DefaultBallSpeed * 0.55f, -Const::DefaultBallSpeed};
    shape.setPosition({paddle.getPosition().x, paddle.getBounds().top - Const::BallRadius - 2.f});
}

void Ball::launch() {
    if (stuckToPaddle) {
        stuckToPaddle = false;
        normalizeVelocity(Const::DefaultBallSpeed);
    }
}

void Ball::reflectX() {
    velocity.x = -velocity.x;
}

void Ball::reflectY() {
    velocity.y = -velocity.y;
}

void Ball::multiplySpeed(float factor) {
    float current = length(velocity);
    float newSpeed = std::clamp(current * factor, Const::MinBallSpeed, Const::MaxBallSpeed);
    normalizeVelocity(newSpeed);
}

void Ball::randomizeDirection() {
    static std::mt19937 rng(std::random_device{}());
    std::uniform_real_distribution<float> angleDist(25.f, 155.f);
    float speed = std::max(length(velocity), Const::DefaultBallSpeed);
    float angle = angleDist(rng) * 3.14159265f / 180.f;
    velocity = {std::cos(angle) * speed, -std::abs(std::sin(angle) * speed)};
}

bool Ball::isStuck() const { return stuckToPaddle; }
void Ball::setStuck(bool value) { stuckToPaddle = value; }
void Ball::setPosition(sf::Vector2f position) { shape.setPosition(position); }
void Ball::setVelocity(sf::Vector2f v) { velocity = v; }
sf::Vector2f Ball::getPosition() const { return shape.getPosition(); }
sf::Vector2f Ball::getVelocity() const { return velocity; }
sf::FloatRect Ball::getBounds() const { return shape.getGlobalBounds(); }
float Ball::getRadius() const { return shape.getRadius(); }

void Ball::normalizeVelocity(float speed) {
    float len = length(velocity);
    if (len < 0.001f) {
        velocity = {speed * 0.6f, -speed};
        len = length(velocity);
    }
    velocity = velocity / len * speed;
}
