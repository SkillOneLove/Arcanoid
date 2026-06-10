#include "Game.h"
#include "Constants.h"
#include "Collision.h"
#include <algorithm>
#include <cmath>
#include <sstream>

namespace {
    float vectorLength(sf::Vector2f v) {
        return std::sqrt(v.x * v.x + v.y * v.y);
    }

    float dot(sf::Vector2f a, sf::Vector2f b) {
        return a.x * b.x + a.y * b.y;
    }
}

Game::Game()
    : window(sf::VideoMode(Const::WindowWidth, Const::WindowHeight), "Arcanoid C++ / SFML"),
      balls{Ball({Const::WindowWidth / 2.f, Const::PaddleY - Const::BallStartOffsetY}, {220.f, -Const::DefaultBallSpeed})} {
    window.setFramerateLimit(Const::FrameRateLimit);

    // Шрифт необязателен. Если arial.ttf нет, игра всё равно работает, просто без текста.
    if (font.loadFromFile("arial.ttf")) {
        infoText.setFont(font);
        infoText.setCharacterSize(Const::InfoTextCharacterSize);
        infoText.setFillColor(sf::Color::White);
        infoText.setPosition(Const::InfoTextX, Const::WindowHeight - Const::InfoTextBottomOffset);
    }

    createLevel();
}

void Game::run() {
    sf::Clock clock;
    while (window.isOpen()) {
        processEvents();
        float dt = clock.restart().asSeconds();
        if (!paused) update(dt);
        draw();
    }
}

void Game::addScore(int delta) {
    score += delta;
}

void Game::spawnBonus(std::unique_ptr<Bonus> bonus) {
    if (bonus) {
        bonuses.push_back(std::move(bonus));
    }
}

void Game::growPaddle() {
    paddle.changeWidth(Const::PaddleGrowFactor);
}

void Game::shrinkPaddle() {
    paddle.changeWidth(Const::PaddleShrinkFactor);
}

void Game::speedUpBalls() {
    for (auto& ball : balls) {
        ball.multiplySpeed(Const::BonusBallSpeedUpFactor);
    }
}

void Game::slowDownBalls() {
    for (auto& ball : balls) {
        ball.multiplySpeed(Const::BonusBallSlowDownFactor);
    }
}

void Game::makePaddleSticky() {
    paddle.setSticky(true);
}

void Game::enableOneTimeBottom() {
    oneTimeBottom = true;
}

void Game::randomizeBalls() {
    for (auto& ball : balls) {
        ball.randomizeDirection();
    }
}

void Game::processEvents() {
    sf::Event event{};
    while (window.pollEvent(event)) {
        if (event.type == sf::Event::Closed) window.close();
        if (event.type == sf::Event::KeyPressed) {
            if (event.key.code == sf::Keyboard::Escape) window.close();
            if (event.key.code == sf::Keyboard::Space) {
                for (auto& ball : balls) ball.launch();
            }
            if (event.key.code == sf::Keyboard::P) paused = !paused;
            if (event.key.code == sf::Keyboard::R) restartGame();
        }
    }
}

void Game::restartGame() {
    score = 0;
    misses = 0;
    oneTimeBottom = false;
    bonuses.clear();
    balls.clear();
    balls.emplace_back(
        sf::Vector2f{Const::WindowWidth / 2.f, Const::PaddleY - Const::BallStartOffsetY},
        sf::Vector2f{220.f, -Const::DefaultBallSpeed}
    );
    paddle.reset();
    createLevel();
}

void Game::update(float dt) {
    paddle.update(dt);

    for (auto& ball : balls) {
        if (ball.isStuck()) {
            ball.setPosition({paddle.getPosition().x, paddle.getBounds().top - ball.getRadius() - Const::BallPaddleOffsetY});
        }
    }

    updateBalls(dt);
    updateBonuses(dt);
    removeDeadObjects();
    updateText();

    if (std::none_of(blocks.begin(), blocks.end(), [](const auto& block) {
            return block->isLevelTarget();
        })) {
        createLevel();
        for (auto& ball : balls) ball.resetOnPaddle(paddle);
    }
}

void Game::draw() {
    window.clear(sf::Color(20, 24, 35));

    for (const auto& block : blocks) block->draw(window);
    for (const auto& bonus : bonuses) bonus->draw(window);
    paddle.draw(window);
    for (const auto& ball : balls) ball.draw(window);

    if (oneTimeBottom) {
        sf::RectangleShape bottom({static_cast<float>(Const::WindowWidth), Const::BottomWallHeight});
        bottom.setPosition(0.f, Const::WindowHeight - Const::BottomWallOffset);
        bottom.setFillColor(sf::Color(255, 230, 80));
        window.draw(bottom);
    }

    if (infoText.getFont()) window.draw(infoText);
    window.display();
}

void Game::createLevel() {
    blocks.clear();

    float totalWidth = Const::BlockCols * Const::BlockWidth + (Const::BlockCols - 1) * Const::BlockGap;
    float startX = (Const::WindowWidth - totalWidth) / 2.f + Const::BlockWidth / 2.f;

    for (int row = 0; row < Const::BlockRows; ++row) {
        for (int col = 0; col < Const::BlockCols; ++col) {
            sf::Vector2f pos{
                startX + col * (Const::BlockWidth + Const::BlockGap),
                Const::LevelStartY + row * (Const::BlockHeight + Const::BlockGap)
            };

            blocks.push_back(createBlockForCell(row, col, pos));
        }
    }
}

void Game::updateBalls(float dt) {
    for (auto& ball : balls) {
        ball.update(dt);
        handleBallWalls(ball);
        handleBallPaddle(ball);
        handleBallBlocks(ball);
    }

    handleBallBallCollisions();

    balls.erase(std::remove_if(balls.begin(), balls.end(), [](const Ball& ball) {
        return ball.getPosition().y > Const::WindowHeight + Const::BallRemoveOffset;
    }), balls.end());

    if (balls.empty()) resetAfterMiss();
}

void Game::updateBonuses(float dt) {
    for (auto& bonus : bonuses) {
        bonus->update(dt);
        if (bonus->isAlive() && intersects(bonus->getBounds(), paddle.getBounds())) {
            bonus->activate(*this);
            bonus->kill();
        }
    }
}

void Game::handleBallWalls(Ball& ball) {
    auto pos = ball.getPosition();
    float r = ball.getRadius();

    if (pos.x - r < 0.f) {
        ball.setPosition({r, pos.y});
        ball.reflectX();
    }
    if (pos.x + r > Const::WindowWidth) {
        ball.setPosition({Const::WindowWidth - r, pos.y});
        ball.reflectX();
    }
    if (pos.y - r < 0.f) {
        ball.setPosition({pos.x, r});
        ball.reflectY();
    }
    if (pos.y + r > Const::WindowHeight && oneTimeBottom) {
        ball.setPosition({pos.x, Const::WindowHeight - r - Const::BottomWallOffset});
        ball.reflectY();
        oneTimeBottom = false;
    }
}

void Game::handleBallPaddle(Ball& ball) {
    if (ball.getVelocity().y > 0.f && collideBallWithRect(ball, paddle.getBounds()) != CollisionSide::None) {
        if (paddle.isSticky()) {
            ball.setStuck(true);
            ball.setPosition({paddle.getPosition().x, paddle.getBounds().top - ball.getRadius() - Const::BallPaddleOffsetY});
            paddle.setSticky(false);
        } else {
            bounceBallFromPaddle(ball, paddle);
        }
    }
}

void Game::handleBallBlocks(Ball& ball) {
    for (auto& block : blocks) {
        if (block->isDestroyed()) continue;
        if (collideBallWithRect(ball, block->getBounds()) == CollisionSide::None) continue;

        block->hit(ball, *this);
        break;
    }
}

void Game::handleBallBallCollisions() {
    if (balls.size() < 2) return;

    for (std::size_t i = 0; i < balls.size(); ++i) {
        for (std::size_t j = i + 1; j < balls.size(); ++j) {
            Ball& a = balls[i];
            Ball& b = balls[j];

            // Прилипший к каретке мяч пока не считается летящим телом.
            if (a.isStuck() || b.isStuck()) continue;

            sf::Vector2f delta = b.getPosition() - a.getPosition();
            float distance = vectorLength(delta);
            float minDistance = a.getRadius() + b.getRadius();

            if (distance <= 0.001f || distance >= minDistance) continue;

            sf::Vector2f normal = delta / distance;
            sf::Vector2f relativeVelocity = a.getVelocity() - b.getVelocity();

            // Если мячи уже разлетаются, достаточно убрать наложение.
            float speedAlongNormal = dot(relativeVelocity, normal);

            float overlap = minDistance - distance;
            a.setPosition(a.getPosition() - normal * (overlap / 2.f + 0.5f));
            b.setPosition(b.getPosition() + normal * (overlap / 2.f + 0.5f));

            if (speedAlongNormal <= 0.f) continue;

            // Упругое столкновение двух одинаковых по массе шариков:
            // меняем только нормальные составляющие скоростей.
            sf::Vector2f impulse = normal * speedAlongNormal;
            a.setVelocity(a.getVelocity() - impulse);
            b.setVelocity(b.getVelocity() + impulse);
        }
    }
}

void Game::addSecondBall() {
    if (balls.empty()) return;
    Ball copy = balls.front();
    copy.setStuck(false);
    copy.setPosition(balls.front().getPosition() + sf::Vector2f{balls.front().getRadius() * Const::NewBallOffsetMultiplier, 0.f});
    sf::Vector2f v = copy.getVelocity();
    copy.setVelocity({-v.x, v.y == 0.f ? -Const::DefaultBallSpeed : v.y});
    balls.push_back(copy);
}

void Game::removeDeadObjects() {
    bonuses.erase(std::remove_if(bonuses.begin(), bonuses.end(), [](const auto& bonus) {
        return !bonus->isAlive();
    }), bonuses.end());
}

void Game::resetAfterMiss() {
    score -= Const::MissScorePenalty;
    ++misses;
    paddle.changeWidth(Const::PaddleMissShrinkFactor);
    balls.emplace_back(
        sf::Vector2f{paddle.getPosition().x, paddle.getBounds().top - Const::BallRadius * 2.f},
        sf::Vector2f{220.f, -Const::DefaultBallSpeed}
    );
    balls.front().resetOnPaddle(paddle);
}

void Game::updateText() {
    if (!infoText.getFont()) return;
    std::ostringstream out;
    out << "Score: " << score
        << "   Misses: " << misses
        << "   Balls: " << balls.size()
        << "   Space: launch   A/D or arrows: move   R: restart   P: pause";
    if (oneTimeBottom) out << "   ONE-TIME BOTTOM ACTIVE";
    infoText.setString(out.str());
}
