#include "Game.h"
#include <algorithm>
#include <vector>

namespace
{
    std::vector<Platform> createPlatforms()
    {
        std::vector<Platform> platforms;

        // Ground
        platforms.emplace_back(
            0.f,
            WINDOW_HEIGHT - GROUND_HEIGHT,
            4000.f,
            GROUND_HEIGHT);

        // Floating platforms
        for (int i = 0; i < 11; i++)
        {
            float x = 350.f + i * 320.f;
            float y = 520.f - (i % 3) * 90.f;
            float w = (i % 2 == 0) ? PLATFORM_WIDTH_WIDE
                                   : PLATFORM_WIDTH_SMALL;
            platforms.emplace_back(x, y, w, PLATFORM_HEIGHT);
        }
        return platforms;
    }
    // an enemy on every 3rd platform
void placeEnemies(Level &level)
{
    auto &platforms = level.getPlatforms();
    for (size_t i = 1; i < platforms.size(); i++)
    {
        if (i % 3 != 0)
            continue;
        sf::FloatRect b = platforms[i].getBounds();
        level.getEnemies().emplace_back(
            sf::Vector2f(b.position.x, b.position.y - 40.f),
            b.position.x,
            b.position.x + b.size.x - 40.f);
    }
}

// a coin above every platform + one on the ground every 400px
void placeCollectibles(Level &level)
{
    auto &platforms = level.getPlatforms();
    for (size_t i = 1; i < platforms.size(); i++)
    {
        sf::FloatRect b = platforms[i].getBounds();
        level.getCollectibles().emplace_back(
            sf::Vector2f(b.position.x + b.size.x / 2.f - 12.f,
                         b.position.y - 50.f),
            (i % 4 == 0) ? 20 : 10);
    }
    float levelWidth = level.getLevelBounds().size.x;
    for (float x = 500.f; x < levelWidth - 200.f; x += 400.f)
    {
        level.getCollectibles().emplace_back(
            sf::Vector2f(x, WINDOW_HEIGHT - GROUND_HEIGHT - 40.f));
    }
}

}

Game::Game() : window(sf::VideoMode(sf::Vector2u(WINDOW_WIDTH, WINDOW_HEIGHT)), "Platformer"), camera(window.getDefaultView()), player(), level(createPlatforms(), sf::FloatRect({0.f, 0.f}, {4000.f, static_cast<float>(WINDOW_HEIGHT)}), sf::Vector2f(100.f, WINDOW_HEIGHT - GROUND_HEIGHT - PLAYER_HEIGHT)), ui(), isMenu(true), isPaused(false), isGameOver(false)
{
    window.setFramerateLimit(FRAME_RATE);

    player.setPosition(level.getPlayerStart());
    placeEnemies(level);
    placeCollectibles(level);
    ui.loadResources();

    updateCamera();
    updateUI();
}

void Game::run()
{
    sf::Clock clock;
    while (window.isOpen())
    {
        float deltaTime = clock.restart().asSeconds();
        processEvents();
        if (!isMenu && !isPaused && !isGameOver)
        {
            update(deltaTime);
        }
        draw();
    }
}

void Game::processEvents()
{
    while (const auto event = window.pollEvent())
    {
        if (event->is<sf::Event::Closed>())
        {
            window.close();
        }
        if (const auto *mouseMoved = event->getIf<sf::Event::MouseMoved>())
        {
            sf::Vector2f mousePosition = window.mapPixelToCoords(mouseMoved->position);
            ui.updateHover(mousePosition, isMenu, isPaused, isGameOver);
        }

        if (const auto *mousePressed =
                event->getIf<sf::Event::MouseButtonPressed>())
        {
            if (mousePressed->button == sf::Mouse::Button::Left)
            {
                sf::Vector2f mousePosition =
                    window.mapPixelToCoords(mousePressed->position);

                UIAction action = ui.handleClick(
                    mousePosition,
                    isMenu,
                    isPaused,
                    isGameOver);

                switch (action)
                {
                case UIAction::Start:
                    isMenu = false;
                    break;

                case UIAction::Resume:
                    isPaused = false;
                    break;

                case UIAction::Restart:
                    resetGame();
                    break;

                case UIAction::MainMenu:
                    resetGame();
                    isMenu = true;
                    break;

                case UIAction::None:
                    break;
                }
            }
        }

        if (const auto *key = event->getIf<sf::Event::KeyPressed>())
        {
            if (isMenu)
            {
                isMenu = false;
                continue;
            }
            if (key->code == sf::Keyboard::Key::Escape)
            {
                if (!isGameOver)
                {
                    isPaused = !isPaused;
                }
            }
            if (key->code == sf::Keyboard::Key::R)
            {
                if (isPaused || isGameOver)
                {
                    resetGame();
                }
            }
            if (key->code == sf::Keyboard::Key::M)
            {
                if (isPaused || isGameOver)
                {
                    resetGame();
                    isMenu = true;
                }
            }
            if (key->code == sf::Keyboard::Key::Enter && isGameOver)
            {
                resetGame();
            }
        }
    }
}

void Game::update(float deltaTime)
{
    player.handleInput();
    player.update(deltaTime);
    player.setOnGround(false);
    level.solveCollision(player);
    level.updateEnemies(deltaTime);
    sf::FloatRect pb = player.getBounds();
    sf::FloatRect lb = level.getLevelBounds();
    float x = std::clamp(pb.position.x, lb.position.x,
                         lb.position.x + lb.size.x - pb.size.x);
    player.setPosition({x, pb.position.y});
    level.updateCollectibles(deltaTime);

    Collision::collectItems(
        player,
        level.getCollectibles(),
        score);

    for (auto &enemy : level.getEnemies())
    {
        Collision::handleCollision(player, enemy);
    }
    checkGameState();
    updateCamera();
    updateUI();
}

void Game::updateCamera()
{
    sf::FloatRect bounds = level.getLevelBounds();
    sf::FloatRect playerBounds = player.getBounds();

    float halfWindowWidth = WINDOW_WIDTH / 2.f;

    float centerX = playerBounds.position.x + playerBounds.size.x / 2.f;
    float minX = bounds.position.x + halfWindowWidth;
    float maxX = bounds.position.x + bounds.size.x - halfWindowWidth;

    if (centerX < minX)
    {
        centerX = minX;
    }

    if (centerX > maxX)
    {
        centerX = maxX;
    }

    float centerY = bounds.position.y + bounds.size.y / 2.f;
    camera.setCenter({centerX, centerY});
}

void Game::draw()
{
    window.clear(sf::Color(25, 25, 35));

    window.setView(camera);

    level.draw(window);
    level.drawEnemies(window);
    level.drawCollectibles(window);
    player.draw(window);

    window.setView(window.getDefaultView());

    ui.draw(window, isMenu, isPaused, isGameOver);
    window.display();
}

void Game::checkGameState()
{
    if (player.getHealth() <= 0)
    {
        isGameOver = true;
    }
}

void Game::updateUI()
{
    ui.updateHealth(player.getHealth());
    ui.updateScore(score.getScore());
}

void Game::resetGame()
{
    player.reset();
    player.setPosition(level.getPlayerStart());

    level.resetEnemies();
    level.resetCollectibles();

    score.reset();

    isMenu = false;
    isPaused = false;
    isGameOver = false;

    updateCamera();
    updateUI();
}
