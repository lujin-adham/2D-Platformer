#pragma once
#include <SFML/Graphics.hpp>
#include <string>

enum class UIAction
{
    None,
    Start,
    Resume,
    Restart,
    MainMenu
};

class UI
{
private:
    sf::Font font;
    sf::Text scoreText;
    sf::Text healthText;
    sf::Text titleText;
    sf::Text messageText;

    sf::RectangleShape overlay;
    sf::RectangleShape menuPanel;

    sf::Texture hudBarsTexture;

    sf::Texture startButtonTexture;
    sf::Texture startButtonHoverTexture;

    sf::Texture exitMenuButtonTexture;
    sf::Texture exitMenuButtonHoverTexture;

    sf::Texture restartButtonTexture;
    sf::Texture restartButtonHoverTexture;

    sf::Texture gameOverTexture;

    bool fontLoaded;
    bool hudLoaded;

    bool startButtonLoaded;
    bool startButtonHoverLoaded;

    bool exitButtonLoaded;
    bool exitButtonHoverLoaded;

    bool restartButtonLoaded;
    bool restartButtonHoverLoaded;

    bool gameOverImageLoaded;

    bool startHovered;
    bool resumeHovered;
    bool restartHovered;
    bool mainMenuHovered;

    
    void drawButton(sf::RenderWindow& window, const sf::Texture& normalTexture, const sf::Texture& hoverTexture, bool hasHoverTexture, bool hovered, const std::string& label, sf::Vector2f center);
    void drawHUD(sf::RenderWindow& window);

    

public:
    UI();
    bool loadResources();

    void draw(sf::RenderWindow& window, bool isMenu, bool isPaused, bool isGameOver);
    void updateScore(int score);
    void updateHealth(int Health);

    void updateHover(sf::Vector2f mousePosition, bool isMenu, bool isPaused, bool isGameOver);

    UIAction handleClick(sf::Vector2f mousePosition, bool isMenu, bool isPaused, bool isGameOver) const;
};