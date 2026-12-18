
#include "Collectible.h"

Collectible::Collectible(sf::Vector2f position, int points)
{
    value = points;
    collected = false;
    initialPosition = position;

    shape.setRadius(12.f);
    shape.setFillColor(sf::Color::Yellow);
    shape.setPosition(position);
}

void Collectible::update(float deltaTime)
{
}

void Collectible::draw(sf::RenderWindow& window)
{
    if (!collected)
    {
        window.draw(shape);
    }
}

bool Collectible::collect()
{
    if (!collected)
    {
        collected = true;
        return true;
    }

    return false;
}

bool Collectible::isCollected() const
{
    return collected;
}

int Collectible::getValue() const
{
    return value;
}

sf::FloatRect Collectible::getBounds() const
{
    return shape.getGlobalBounds();
}
void Collectible::reset()
{
    collected = false;
    shape.setPosition(initialPosition);
}
