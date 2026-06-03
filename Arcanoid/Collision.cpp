#include "Collision.h"
#include "Ball.h"
#include "Paddle.h"
#include "Constants.h"
#include <algorithm>
#include <cmath>

bool intersects(const sf::FloatRect& a, const sf::FloatRect& b) {
    return a.intersects(b);
}

CollisionSide collideBallWithRect(Ball& ball, const sf::FloatRect& rect) {
    sf::Vector2f c = ball.getPosition();
    float r = ball.getRadius();

    float nearestX = std::clamp(c.x, rect.left, rect.left + rect.width);
    float nearestY = std::clamp(c.y, rect.top, rect.top + rect.height);

    float dx = c.x - nearestX;
    float dy = c.y - nearestY;

    if (dx * dx + dy * dy > r * r) return CollisionSide::None;

    float overlapLeft = (c.x + r) - rect.left;
    float overlapRight = (rect.left + rect.width) - (c.x - r);
    float overlapTop = (c.y + r) - rect.top;
    float overlapBottom = (rect.top + rect.height) - (c.y - r);

    float minX = std::min(overlapLeft, overlapRight);
    float minY = std::min(overlapTop, overlapBottom);

    if (minX < minY) {
        ball.reflectX();
        return CollisionSide::LeftRight;
    }

    ball.reflectY();
    return CollisionSide::TopBottom;
}

void bounceBallFromPaddle(Ball& ball, const Paddle& paddle) {
    auto p = paddle.getBounds();
    float paddleCenter = p.left + p.width / 2.f;
    float relative = (ball.getPosition().x - paddleCenter) / (p.width / 2.f);
    relative = std::clamp(relative, -1.f, 1.f);

    float speed = std::sqrt(ball.getVelocity().x * ball.getVelocity().x + ball.getVelocity().y * ball.getVelocity().y);
    float vx = relative * speed * 0.85f;
    float vy = -std::sqrt(std::max(speed * speed - vx * vx, 1.f));
    ball.setVelocity({vx, vy});
    ball.setPosition({ball.getPosition().x, p.top - ball.getRadius() - 1.f});
}
