#include "Player.h"
#include <algorithm>

namespace {
    const float SPEED = 250.f;
    const float JUMP_SPEED = 650.f;
    const float GRAVITY = 1200.f;
    const int COLUMNS = 5;
    const int ROWS = 4;            // 0 idle, 1 walk, 2 run, 3 jump
    const float FRAME_TIME = 0.1f;
}

Player::Player() {
    shape.setSize({50.f, 90.f});
    shape.setFillColor(sf::Color::Red);
    shape.setPosition({100.f, 100.f});

    if (texture.loadFromFile("assets/textures/player.png")) {
        sprite.emplace(texture);
        frameSize = sf::Vector2i(texture.getSize());
        frameSize.x /= COLUMNS;
        frameSize.y /= ROWS;
        sprite->setTextureRect({{0, 0}, frameSize});
        sprite->setOrigin({frameSize.x / 2.f, static_cast<float>(frameSize.y)});
    }
}

void Player::handleInput() {
    using Key = sf::Keyboard::Key;

    velocity.x = 0.f;

    if (sf::Keyboard::isKeyPressed(Key::A) ||
        sf::Keyboard::isKeyPressed(Key::Left)) {
        velocity.x = -SPEED;
    }

    if (sf::Keyboard::isKeyPressed(Key::D) ||
        sf::Keyboard::isKeyPressed(Key::Right)) {
        velocity.x = SPEED;
    }

    if (sf::Keyboard::isKeyPressed(Key::W) ||
        sf::Keyboard::isKeyPressed(Key::Up) ||
        sf::Keyboard::isKeyPressed(Key::Space)) {
        jump();
    }
}

void Player::jump() {
    if (onGround) {
        velocity.y = -JUMP_SPEED;
        onGround = false;
    }
}

void Player::update(float deltaTime) {
    velocity.y += GRAVITY * deltaTime;
    shape.move(velocity * deltaTime);
    damageCooldown = std::max(0.f, damageCooldown - deltaTime);

    animTime += deltaTime;
    if (animTime >= FRAME_TIME) {
        animTime = 0.f;
        frame = (frame + 1) % COLUMNS;
    }

    int row = 0;                               // standing
    int column = frame < 3 ? 0 : 1;
    if (!onGround) {
        row = 3;
        column = velocity.y < 0.f ? 2 : 3;     // going up / falling
    } else if (velocity.x != 0.f) {
        row = 2;  
        column = frame ;                             // running
    }
    if (sprite) sprite->setTextureRect({{column * frameSize.x, row * frameSize.y}, frameSize});
}

void Player::takeDamage(int damage)
{
    if (damageCooldown <= 0.f)
    {
        health = std::max(0, health - damage);
        damageCooldown = 1.f;
    }
}

void Player::reset() {
    velocity = {0.f, 0.f};
    health = 100;
    onGround = false;
    facingRight = true;
    animTime = 0.f;
    frame = 0;
    damageCooldown = 0.f;
}

void Player::draw(sf::RenderWindow& window) {
    if (!sprite) {               // image not found: draw the box
        window.draw(shape);
        return;
    }
    if (velocity.x > 0.f) facingRight = true;
    if (velocity.x < 0.f) facingRight = false;

    float scale = shape.getSize().y / frameSize.y;
    sprite->setScale({facingRight ? scale : -scale, scale});
    sprite->setPosition({shape.getPosition().x + shape.getSize().x / 2.f,
                         shape.getPosition().y + shape.getSize().y});
    window.draw(*sprite);
}

