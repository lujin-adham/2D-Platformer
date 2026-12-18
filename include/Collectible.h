#ifndef COLLECTIBLE_H
#define COLLECTIBLE_H

#include "Entity.h"

class Collectible : public Entity
{
private:
    sf::CircleShape shape;
    sf::Vector2f initialPosition;
    
    int value;
    bool collected = false;

public:
    Collectible(sf::Vector2f position, int points = 10);

    void update(float deltaTime) override;
    void draw(sf::RenderWindow& window) override;

    bool collect();
    bool isCollected() const;
    int getValue() const;
    sf::FloatRect getBounds() const;
    void reset();
};

#endif