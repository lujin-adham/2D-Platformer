#pragma once

#include "Entity.h"

class Enemy : public Entity
{
private:
    sf::RectangleShape shape;
    sf::Vector2f initialPosition;
    
    float speed;
    float leftBound;
    float rightBound;
    int direction = 1;

public:
    Enemy(sf::Vector2f position, float left, float right, float enemySpeed = 120.f);

    void update(float deltaTime) override;
    void move(float deltaTime);
    void draw(sf::RenderWindow& window) override;
    void reset();
    sf::FloatRect getBounds() const;
};