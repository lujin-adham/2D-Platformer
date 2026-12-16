#pragma once
#include "Entity.h"
#include <optional>

class Player : public Entity {
public:
    Player();
    void handleInput();
    void update(float deltaTime) override;
    void draw(sf::RenderWindow& window) override;
    void jump();
    void takeDamage(int damage);
    void reset();
    int getHealth() const { return health; }
    sf::FloatRect getBounds() const { return shape.getGlobalBounds(); }
    // Added by Lujin =>
    void setPosition(sf::Vector2f pos) { shape.setPosition(pos); }
    void setVelocityY(float vy) { velocity.y = vy; }
    void setOnGround(bool grounded) { onGround = grounded; }

private:
    sf::RectangleShape shape;   // hitbox (used for collision)
    sf::Texture texture;        // the loaded image
    std::optional<sf::Sprite> sprite;
    bool facingRight = true;
    sf::Vector2i frameSize;     // size of one frame in the sheet
    float animTime = 0.f;
    int frame = 0;
    sf::Vector2f velocity;
    bool onGround = false;
    int health = 100;
    float damageCooldown = 0.f;
};