#include "Enemy.h"

Enemy::Enemy(sf::Vector2f position, float left, float right, float enemySpeed)
{
    speed = enemySpeed;
    leftBound = left;
    rightBound = right;
    direction = 1;
    initialPosition = position;

    shape.setSize(sf::Vector2f(40.f, 40.f));
    shape.setFillColor(sf::Color::Red);
    shape.setPosition(position);
}

void Enemy::update(float deltaTime)
{
    move(deltaTime);
}

void Enemy::move(float deltaTime)
{
    sf::Vector2f position = shape.getPosition();

    position.x += speed * direction * deltaTime;

    if (position.x <= leftBound)
    {
        position.x = leftBound;
        direction = 1;
    }

    if (position.x >= rightBound)
    {
        position.x = rightBound;
        direction = -1;
    }

    shape.setPosition(position);
}

void Enemy::draw(sf::RenderWindow& window)
{
    window.draw(shape);
}

sf::FloatRect Enemy::getBounds() const
{
    return shape.getGlobalBounds();
}

void Enemy::reset()
{
    shape.setPosition(initialPosition);
    direction = 1;
}