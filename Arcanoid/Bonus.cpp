#include "Bonus.h"
#include "Constants.h"
#include "Game.h"
#include <array>
#include <random>

class PaddleGrowBonus final : public Bonus {
public:
    explicit PaddleGrowBonus(sf::Vector2f position)
        : Bonus(position, sf::Color(80, 220, 120)) {}

    void activate(Game& game) override { game.growPaddle(); }
};

class PaddleShrinkBonus final : public Bonus {
public:
    explicit PaddleShrinkBonus(sf::Vector2f position)
        : Bonus(position, sf::Color(220, 80, 80)) {}

    void activate(Game& game) override { game.shrinkPaddle(); }
};

class BallSpeedUpBonus final : public Bonus {
public:
    explicit BallSpeedUpBonus(sf::Vector2f position)
        : Bonus(position, sf::Color(255, 190, 60)) {}

    void activate(Game& game) override { game.speedUpBalls(); }
};

class BallSlowDownBonus final : public Bonus {
public:
    explicit BallSlowDownBonus(sf::Vector2f position)
        : Bonus(position, sf::Color(80, 220, 220)) {}

    void activate(Game& game) override { game.slowDownBalls(); }
};

class StickyPaddleBonus final : public Bonus {
public:
    explicit StickyPaddleBonus(sf::Vector2f position)
        : Bonus(position, sf::Color(180, 90, 255)) {}

    void activate(Game& game) override { game.makePaddleSticky(); }
};

class OneTimeBottomBonus final : public Bonus {
public:
    explicit OneTimeBottomBonus(sf::Vector2f position)
        : Bonus(position, sf::Color(255, 255, 90)) {}

    void activate(Game& game) override { game.enableOneTimeBottom(); }
};

class RandomTrajectoryBonus final : public Bonus {
public:
    explicit RandomTrajectoryBonus(sf::Vector2f position)
        : Bonus(position, sf::Color(255, 120, 210)) {}

    void activate(Game& game) override { game.randomizeBalls(); }
};

class SecondBallBonus final : public Bonus {
public:
    explicit SecondBallBonus(sf::Vector2f position)
        : Bonus(position, sf::Color(230, 230, 230)) {}

    void activate(Game& game) override { game.addSecondBall(); }
};

namespace {
    std::unique_ptr<Bonus> createPaddleGrowBonus(sf::Vector2f position) {
        return std::make_unique<PaddleGrowBonus>(position);
    }

    std::unique_ptr<Bonus> createPaddleShrinkBonus(sf::Vector2f position) {
        return std::make_unique<PaddleShrinkBonus>(position);
    }

    std::unique_ptr<Bonus> createBallSpeedUpBonus(sf::Vector2f position) {
        return std::make_unique<BallSpeedUpBonus>(position);
    }

    std::unique_ptr<Bonus> createBallSlowDownBonus(sf::Vector2f position) {
        return std::make_unique<BallSlowDownBonus>(position);
    }

    std::unique_ptr<Bonus> createStickyPaddleBonus(sf::Vector2f position) {
        return std::make_unique<StickyPaddleBonus>(position);
    }

    std::unique_ptr<Bonus> createOneTimeBottomBonus(sf::Vector2f position) {
        return std::make_unique<OneTimeBottomBonus>(position);
    }

    std::unique_ptr<Bonus> createRandomTrajectoryBonus(sf::Vector2f position) {
        return std::make_unique<RandomTrajectoryBonus>(position);
    }

    std::unique_ptr<Bonus> createSecondBallBonus(sf::Vector2f position) {
        return std::make_unique<SecondBallBonus>(position);
    }

    const std::array<BonusFactory, Const::BonusVariantsCount>& bonusFactories() {
        static const std::array<BonusFactory, Const::BonusVariantsCount> factories = {
            createPaddleGrowBonus,
            createPaddleShrinkBonus,
            createBallSpeedUpBonus,
            createBallSlowDownBonus,
            createStickyPaddleBonus,
            createOneTimeBottomBonus,
            createRandomTrajectoryBonus,
            createSecondBallBonus
        };
        return factories;
    }
}

Bonus::Bonus(sf::Vector2f position, sf::Color color) {
    shape.setSize({Const::BonusSize, Const::BonusSize});
    shape.setOrigin(Const::BonusSize / 2.f, Const::BonusSize / 2.f);
    shape.setPosition(position);
    shape.setFillColor(color);
}

void Bonus::update(float dt) {
    shape.move(0.f, Const::BonusFallSpeed * dt);
    if (shape.getPosition().y > Const::WindowHeight + Const::BonusRemoveOffset) {
        alive = false;
    }
}

void Bonus::draw(sf::RenderWindow& window) const {
    window.draw(shape);
}

sf::FloatRect Bonus::getBounds() const {
    return shape.getGlobalBounds();
}

bool Bonus::isAlive() const {
    return alive;
}

void Bonus::kill() {
    alive = false;
}

BonusFactory randomBonusFactory() {
    static std::mt19937 rng(std::random_device{}());
    const auto& factories = bonusFactories();
    std::uniform_int_distribution<std::size_t> dist(0, factories.size() - 1);
    return factories[dist(rng)];
}

std::unique_ptr<Bonus> makeRandomBonus(sf::Vector2f position) {
    return randomBonusFactory()(position);
}
