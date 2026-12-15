#include "UI.h"
#include <string>
#include <algorithm>

namespace
{
    float BUTTON_WIDTH = 240.f;
    float BUTTON_HEIGHT = 60.f;
    float BUTTON_SCALE = 5.f;

    const sf::Vector2f START_POSITION(640.f, 470.f);

    const sf::Vector2f RESUME_POSITION(640.f, 350.f);
    const sf::Vector2f RESTART_POSITION(640.f, 430.f);
    const sf::Vector2f MAIN_MENU_POSITION(640.f, 510.f);

    const sf::Vector2f RETRY_POSITION(640.f, 450.f);
    const sf::Vector2f GAME_OVER_MENU_POSITION(640.f, 530.f);

    bool isInsideButton(sf::Vector2f mousePosition, sf::Vector2f center)
    {
        float left = center.x - BUTTON_WIDTH / 2.f;
        float right = center.x + BUTTON_WIDTH / 2.f;

        float top = center.y - BUTTON_HEIGHT / 2.f;
        float bottom = center.y + BUTTON_HEIGHT / 2.f;

        return mousePosition.x >= left &&
               mousePosition.x <= right &&
               mousePosition.y >= top &&
               mousePosition.y <= bottom;
    }

    void centerText(sf::Text &text, sf::Vector2f position)
    {
        sf::FloatRect bounds = text.getLocalBounds();

        text.setOrigin({bounds.position.x + bounds.size.x / 2.f,
                        bounds.position.y + bounds.size.y / 2.f});

        text.setPosition(position);
    }
}

UI::UI() : scoreText(font, "SCORE: 0", 22),
           healthText(font, "HP: 100", 18),
           titleText(font, "PLATFORMER", 52),
           messageText(font, "", 22),
           fontLoaded(false),
           hudLoaded(false),
           startButtonLoaded(false),
           startButtonHoverLoaded(false),
           exitButtonLoaded(false),
           exitButtonHoverLoaded(false),
           restartButtonLoaded(false),
           restartButtonHoverLoaded(false),
           gameOverImageLoaded(false),
           startHovered(false),
           resumeHovered(false),
           restartHovered(false),
           mainMenuHovered(false)
{
    scoreText.setFillColor(sf::Color::White);
    healthText.setFillColor(sf::Color(230, 55, 65));
    healthText.setOutlineColor(sf::Color(35, 15, 20));
    healthText.setOutlineThickness(2.f);

    titleText.setFillColor(sf::Color(230, 240, 255));
    titleText.setOutlineColor(sf::Color(20, 35, 255));
    titleText.setOutlineThickness(3.f);
    messageText.setFillColor(sf::Color(210, 220, 55));
    overlay.setFillColor(sf::Color(80, 150, 85, 100));
    menuPanel.setFillColor(sf::Color(12, 20, 35, 235));
    menuPanel.setOutlineColor(sf::Color(100, 150, 185));
    menuPanel.setOutlineThickness(3.f);
}

bool UI::loadResources()
{
    fontLoaded = font.openFromFile("assets/fonts/Orbitron-Bold.ttf");

    hudLoaded = hudBarsTexture.loadFromFile("assets/UI/HUD/04.png");

    startButtonLoaded = startButtonTexture.loadFromFile("assets/UI/Buttons/StartButton.png");

    startButtonHoverLoaded = startButtonHoverTexture.loadFromFile("assets/UI/Buttons/StartButtonHover.png");

    exitButtonLoaded = exitMenuButtonTexture.loadFromFile("assets/UI/Buttons/ExitMenuButton.png");

    exitButtonHoverLoaded = exitMenuButtonHoverTexture.loadFromFile("assets/UI/Buttons/ExitMenuButtonHover.png");

    restartButtonLoaded = restartButtonTexture.loadFromFile("assets/UI/Buttons/RestartButton.png");

    restartButtonHoverLoaded = restartButtonHoverTexture.loadFromFile("assets/UI/Buttons/RestartButtonHover.png");

    gameOverImageLoaded = gameOverTexture.loadFromFile("assets/UI/GameOver.png");

    return fontLoaded;
}

void UI::drawButton(
    sf::RenderWindow &window,
    const sf::Texture &normalTexture,
    const sf::Texture &hoverTexture,
    bool hasHoverTexture,
    bool hovered,
    const std::string &label,
    sf::Vector2f center)
{
    const sf::Texture &selectedTexture =
        (hovered && hasHoverTexture) ? hoverTexture : normalTexture;

    sf::Sprite button(selectedTexture);

    button.setScale({BUTTON_SCALE, BUTTON_SCALE});

    sf::Vector2u textureSize = selectedTexture.getSize();

    button.setOrigin({textureSize.x / 2.f,
                      textureSize.y / 2.f});

    button.setPosition(center);

    window.draw(button);

    sf::Text buttonText(font, label, 18);

    buttonText.setFillColor(sf::Color::White);
    buttonText.setOutlineColor(sf::Color(15, 25, 35));
    buttonText.setOutlineThickness(1.f);

    centerText(buttonText, center);

    window.draw(buttonText);
}

void UI::drawHUD(sf::RenderWindow &window)
{
    if (!fontLoaded)
        return;

    sf::RectangleShape healthBackground({240.f, 24.f});

    healthBackground.setPosition({24.f, 24.f});
    healthBackground.setFillColor(sf::Color(20, 25, 35, 220));
    healthBackground.setOutlineColor(sf::Color(180, 195, 210));
    healthBackground.setOutlineThickness(2.f);

    window.draw(healthBackground);

    std::string healthString = healthText.getString().toAnsiString();

    int health = 100;

    try
    {
        std::size_t position = healthString.find(':');

        if (position != std::string::npos)
        {
            health = std::stoi(healthString.substr(position + 1));
        }
    }
    catch (...)
    {
        health = 100;
    }

    health = std::clamp(health, 0, 100);

    sf::RectangleShape healthFill({232.f * (health / 100.f),
                                   16.f});

    healthFill.setPosition({28.f, 28.f});
    healthFill.setFillColor(sf::Color(220, 55, 65));

    window.draw(healthFill);

    if (hudLoaded)
    {
        sf::Sprite frame(hudBarsTexture);

        frame.setTextureRect(
            sf::IntRect({0, 0}, {48, 12}));

        frame.setScale({5.f, 2.f});
        frame.setPosition({24.f, 24.f});

        window.draw(frame);
    }

    healthText.setPosition({30.f, 58.f});
    window.draw(healthText);

    scoreText.setPosition({1050.f, 25.f});
    window.draw(scoreText);
}

void UI::draw(sf::RenderWindow &window, bool isMenu, bool isPaused, bool isGameOver)
{
    if (!fontLoaded)
    {
        return;
    }

    sf::Vector2u windowSize = window.getSize();

    overlay.setSize({static_cast<float>(windowSize.x),
                     static_cast<float>(windowSize.y)});

    if (!isMenu)
    {
        drawHUD(window);
    }

    if (!isMenu && !isPaused && !isGameOver)
    {
        return;
    }

    window.draw(overlay);

    if (isMenu)
    {
        titleText.setString("PLATFORMER");
        titleText.setCharacterSize(58);
        titleText.setFillColor(sf::Color(225, 240, 255));

        centerText(titleText, {640.f, 280.f});

        window.draw(titleText);

        drawButton(
            window,
            startButtonTexture,
            startButtonHoverTexture,
            startButtonHoverLoaded,
            startHovered,
            "START",
            START_POSITION);
    }

    else if (isPaused)
    {

        titleText.setString("PAUSED");
        titleText.setCharacterSize(46);
        titleText.setFillColor(sf::Color(225, 240, 255));

        centerText(titleText, {640.f, 265.f});

        window.draw(titleText);

        drawButton(
            window,
            startButtonTexture,
            startButtonHoverTexture,
            startButtonHoverLoaded,
            resumeHovered,
            "RESUME",
            RESUME_POSITION);

        drawButton(
            window,
            startButtonTexture,
            startButtonHoverTexture,
            startButtonHoverLoaded,
            restartHovered,
            "RESTART",
            RESTART_POSITION);

        drawButton(
            window,
            exitMenuButtonTexture,
            exitMenuButtonHoverTexture,
            exitButtonHoverLoaded,
            mainMenuHovered,
            "MAIN MENU",
            MAIN_MENU_POSITION);
    }

    else if (isGameOver)
    {
        menuPanel.setSize({500.f, 360.f});
        menuPanel.setOrigin({250.f, 180.f});
        menuPanel.setPosition({640.f, 430.f});

        window.draw(menuPanel);

        if (gameOverImageLoaded)
        {
            sf::Sprite gameOverImage(gameOverTexture);

            sf::Vector2u imageSize = gameOverTexture.getSize();

            float scale = 300.f / static_cast<float>(
                                      std::max(imageSize.x, imageSize.y));

            gameOverImage.setScale({scale, scale});

            gameOverImage.setOrigin({imageSize.x / 2.f,
                                     imageSize.y / 2.f});

            gameOverImage.setPosition({640.f, 300.f});

            window.draw(gameOverImage);
        }
        else
        {
            titleText.setString("GAME OVER");
            titleText.setCharacterSize(48);
            titleText.setFillColor(sf::Color(230, 65, 75));

            centerText(titleText, {640.f, 300.f});

            window.draw(titleText);
        }

        drawButton(
            window, startButtonTexture, startButtonHoverTexture, startButtonHoverLoaded, restartHovered, "RETRY", RETRY_POSITION);

        drawButton(
            window, exitMenuButtonTexture, exitMenuButtonHoverTexture, exitButtonHoverLoaded, mainMenuHovered, "MAIN MENU", GAME_OVER_MENU_POSITION);
    }
}

void UI::updateScore(int score)
{
    scoreText.setString("Score: " + std::to_string(score));
}

void UI::updateHealth(int health)
{
    healthText.setString("Health: " + std::to_string(health));
}

void UI::updateHover(
    sf::Vector2f mousePosition,
    bool isMenu,
    bool isPaused,
    bool isGameOver)
{
    startHovered = false;
    resumeHovered = false;
    restartHovered = false;
    mainMenuHovered = false;

    if (isMenu)
    {
        startHovered = isInsideButton(
            mousePosition,
            START_POSITION);
    }

    else if (isPaused)
    {
        resumeHovered = isInsideButton(
            mousePosition,
            RESUME_POSITION);

        restartHovered = isInsideButton(
            mousePosition,
            RESTART_POSITION);

        mainMenuHovered = isInsideButton(
            mousePosition,
            MAIN_MENU_POSITION);
    }

    else if (isGameOver)
    {
        restartHovered = isInsideButton(
            mousePosition,
            RETRY_POSITION);

        mainMenuHovered = isInsideButton(
            mousePosition,
            GAME_OVER_MENU_POSITION);
    }
}

UIAction UI::handleClick(sf::Vector2f mousePosition, bool isMenu, bool isPaused, bool isGameOver) const
{
    if (isMenu)
    {
        if (isInsideButton(mousePosition, START_POSITION))
            return UIAction::Start;
    }

    else if (isPaused)
    {
        if (isInsideButton(mousePosition, RESUME_POSITION))
            return UIAction::Resume;

        if (isInsideButton(mousePosition, RESTART_POSITION))
            return UIAction::Restart;

        if (isInsideButton(mousePosition, MAIN_MENU_POSITION))
            return UIAction::MainMenu;
    }

    else if (isGameOver)
    {
        if (isInsideButton(mousePosition, RETRY_POSITION))
            return UIAction::Restart;

        if (isInsideButton(mousePosition, GAME_OVER_MENU_POSITION))
            return UIAction::MainMenu;
    }

    return UIAction::None;
}