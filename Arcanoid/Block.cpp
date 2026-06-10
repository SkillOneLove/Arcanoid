#include "Block.h"
#include "Ball.h"
#include "Constants.h"
#include "Game.h"

class NormalBlock final : public Block {
public:
    explicit NormalBlock(sf::Vector2f position)
        : Block(position, sf::Color(90, 200, 120)) {}
};

class UnbreakableBlock final : public Block {
public:
    explicit UnbreakableBlock(sf::Vector2f position)
        : Block(position, sf::Color(110, 110, 110), Const::UnbreakableBlockHealth) {}

    void hit(Ball& ball, Game& game) override {
        (void)ball;
        (void)game;
    }

    bool isLevelTarget() const override { return false; }
};

class HealthBlock final : public Block {
public:
    explicit HealthBlock(sf::Vector2f position)
        : Block(position, sf::Color(220, 80, 80), Const::HealthBlockHealth) {}

protected:
    void updateAppearance() override {
        if (health >= 3) {
            shape.setFillColor(sf::Color(220, 80, 80));
        } else if (health == 2) {
            shape.setFillColor(sf::Color(220, 150, 80));
        } else {
            shape.setFillColor(sf::Color(220, 220, 80));
        }
    }
};

class SpeedUpBlock final : public Block {
public:
    explicit SpeedUpBlock(sf::Vector2f position)
        : Block(position, sf::Color(255, 170, 70)) {}

protected:
    void onHit(Ball& ball, Game& game) override {
        (void)game;
        ball.multiplySpeed(Const::BlockSpeedUpFactor);
    }
};

class BonusBlock final : public Block {
public:
    BonusBlock(sf::Vector2f position, BonusFactory factory)
        : Block(position, sf::Color(90, 130, 250)), bonusFactory(factory) {}

protected:
    void onDestroyed(Game& game) override {
        if (bonusFactory != nullptr) {
            game.spawnBonus(bonusFactory(getCenter()));
        }
    }

private:
    BonusFactory bonusFactory;
};

Block::Block(sf::Vector2f position, sf::Color color, int health)
    : health(health) {
    shape.setSize({Const::BlockWidth, Const::BlockHeight});
    shape.setOrigin(Const::BlockWidth / 2.f, Const::BlockHeight / 2.f);
    shape.setPosition(position);
    shape.setFillColor(color);
}

void Block::draw(sf::RenderWindow& window) const {
    if (!destroyed) {
        window.draw(shape);
    }
}

void Block::hit(Ball& ball, Game& game) {
    if (destroyed) {
        return;
    }

    onHit(ball, game);
    --health;
    game.addScore(Const::ScorePerBlockHit);

    if (health <= 0) {
        destroyed = true;
        onDestroyed(game);
    } else {
        updateAppearance();
    }
}

bool Block::isDestroyed() const {
    return destroyed;
}

bool Block::isLevelTarget() const {
    return !destroyed;
}

sf::Vector2f Block::getCenter() const {
    return shape.getPosition();
}

sf::FloatRect Block::getBounds() const {
    return shape.getGlobalBounds();
}

void Block::onHit(Ball& ball, Game& game) {
    (void)ball;
    (void)game;
}

void Block::onDestroyed(Game& game) {
    (void)game;
}

void Block::updateAppearance() {}

std::unique_ptr<Block> createBlockForCell(int row, int col, sf::Vector2f position) {
    if (row == 0 && col % 3 == 0) {
        return std::make_unique<UnbreakableBlock>(position);
    }

    if (row == 1 && col % 2 == 0) {
        return std::make_unique<HealthBlock>(position);
    }

    if (row == 2 && col % 3 == 1) {
        return std::make_unique<SpeedUpBlock>(position);
    }

    if ((row + col) % 4 == 0) {
        return std::make_unique<BonusBlock>(position, randomBonusFactory());
    }

    return std::make_unique<NormalBlock>(position);
}
