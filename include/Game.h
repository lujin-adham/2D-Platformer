#pragma once
#include <SFML/Graphics.hpp>

#include "Constants.h"
#include "Player.h"
#include "Level.h"
#include "Enemy.h"
#include "Collectible.h"
#include "Score.h"
#include "Collision.h"
#include "UI.h"

#include <vector>
class Game
{

private:
    sf::RenderWindow window;
    sf::View camera;

    Player player;
    Level level;
    Score score;
    UI ui;

    bool isMenu;
    bool isPaused;
    bool isGameOver;

    void processEvents();
    void update(float deltaTime);
    void draw();

    void updateCamera();
    void checkGameState();
    void updateUI();

public:
    Game();
    
    void run();
    void resetGame();
};