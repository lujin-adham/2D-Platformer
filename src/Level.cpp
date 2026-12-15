#include "Level.h"
#include <algorithm>
#include "Constants.h"
Level::Level(vector<Platform>p, FloatRect Lbounds, Vector2f Pstart)
{
    platforms=p;
    levelbounds=Lbounds;
    playerStart=Pstart;
    if (!sky.loadFromFile("assets/textures/Backgrounds/bg_layer1.png") ||
        !trees.loadFromFile("assets/textures/Backgrounds/bg_layer2.png") ||
        !hills.loadFromFile("assets/textures/Backgrounds/bg_layer3.png") ||
        !nearHills.loadFromFile("assets/textures/Backgrounds/bg_layer4.png") ||
        !grass.loadFromFile("assets/textures/Backgrounds/bg_layer5.png") ||
        !treeT.loadFromFile("assets/textures/Props/Tree.png") ||
        !bushT.loadFromFile("assets/textures/Props/Bush.png") ||
        !flowerT.loadFromFile("assets/textures/Props/Flower_1.png") ||
        !tallGrassT.loadFromFile("assets/textures/Props/TallGrass_1.png") ||
        !stoneT.loadFromFile("assets/textures/Props/Stone_3.png"))
    {
        throw std::runtime_error("Failed to load Level textures");
    }
}
// Draws one background image repeated across the screen.
// speed: 0 = never moves (sky), bigger = moves faster with the camera (closer to us)
void Level::drawLayer(RenderWindow&window, Texture& texture, float speed, float yOffset)
{
    float scale = static_cast<float>(WINDOW_HEIGHT) / texture.getSize().y;  // fit the screen height
    float width = texture.getSize().x * scale;
    float screenLeft = window.getView().getCenter().x - WINDOW_WIDTH / 2.f;  // left edge of the camera

    float shift = std::fmod(screenLeft * speed, width);   // how much this layer slid

    Sprite sprite(texture);
    sprite.setScale({scale, scale});
    for (float x = screenLeft - shift; x < screenLeft + WINDOW_WIDTH; x += width)
    {
        sprite.setPosition({x, yOffset});
        window.draw(sprite);
    }
}
// Draws one decoration standing on bottomY (its feet are at bottomY)
void Level::drawProp(RenderWindow&window, Texture& texture, float x, float bottomY)
{
    float scale = TILE_SIZE / TILESET_TILE_SIZE;   // 2x, same as the tiles
    Sprite sprite(texture);
    sprite.setScale({scale, scale});
    sprite.setPosition({x, bottomY - texture.getSize().y * scale});
    window.draw(sprite);
}
void Level::draw(RenderWindow&window)
{
    drawLayer(window, sky, 0.f, 0.f);
    drawLayer(window, trees, 0.1f, 0.f);
    drawLayer(window, hills, 0.25f, 0.f);
    drawLayer(window, nearHills, 0.4f, 0.f);
    drawLayer(window, grass, 0.6f, GROUND_HEIGHT - 8.f);   // pushed down so the ground hides its dark bottom

    // 2) decorations on the ground, every 150 pixels
    float groundTop = WINDOW_HEIGHT - GROUND_HEIGHT;
    for (float x = 260.f; x < levelbounds.size.x - 100.f; x += 150.f)
    {
        int n = static_cast<int>(x / 150.f) % 6;
        if (n == 0)      drawProp(window, bushT, x, groundTop);
        else if (n == 1) drawProp(window, tallGrassT, x, groundTop);
        else if (n == 2) drawProp(window, treeT, x, groundTop);
        else if (n == 3) drawProp(window, flowerT, x, groundTop);
        else if (n == 4) drawProp(window, stoneT, x, groundTop);
    }

    // 3) a little grass on top of each floating platform (platform 0 is the ground)
    for (size_t i = 1; i < platforms.size(); i++)
    {
        FloatRect b = platforms[i].getBounds();
        drawProp(window, tallGrassT, b.position.x + 20.f, b.position.y);
    }

    // 4) the platforms themselves
    for (auto& platform : platforms)
    {
        platform.draw(window);
    }
}
vector<Platform>& Level::getPlatforms()
{
    return platforms;
}
Vector2f Level::getPlayerStart()
{
    return playerStart;
}
FloatRect Level::getLevelBounds()
{
    return levelbounds;
}
bool Level::checkCollision(FloatRect platformBounds,FloatRect playerBounds)
{
    if(platformBounds.findIntersection(playerBounds))
    {
        return true;
    }
    else
    {
        return false;
    }
}
void Level::solveCollision(Player&player)
{
    for (auto& platform : platforms)
    {
        FloatRect platformB = platform.getBounds();
        FloatRect playerB = player.getBounds();
        if (checkCollision(platformB,playerB))
        {
            float overlapLeft   = (playerB.position.x + playerB.size.x) - platformB.position.x;
            float overlapRight  = (platformB.position.x + platformB.size.x) - playerB.position.x;
            float overlapTop    = (playerB.position.y + playerB.size.y) - platformB.position.y;
            float overlapBottom = (platformB.position.y + platformB.size.y) - playerB.position.y;
        
            float minOverlapX = std::min(overlapLeft, overlapRight);
            float minOverlapY = std::min(overlapTop, overlapBottom);
        
            if (minOverlapY < minOverlapX)
            {
                if (overlapTop < overlapBottom) {
                    player.setPosition({playerB.position.x, platformB.position.y - playerB.size.y});
                    player.setVelocityY(0.f);
                    player.setOnGround(true);
                } else {
                    player.setPosition({playerB.position.x, platformB.position.y + platformB.size.y});
                    player.setVelocityY(0.f);
                }
            }
            else 
            {
                if (overlapLeft < overlapRight) {
                    player.setPosition({platformB.position.x - playerB.size.x, playerB.position.y});
                } else {
                    player.setPosition({platformB.position.x + platformB.size.x, playerB.position.y});
                }
            }
        }
    }
    // keep the player inside the level (left and right walls)
    FloatRect pb = player.getBounds();
    float levelLeft = levelbounds.position.x;
    float levelRight = levelbounds.position.x + levelbounds.size.x;
    if (pb.position.x < levelLeft)
        player.setPosition({levelLeft, pb.position.y});
    else if (pb.position.x + pb.size.x > levelRight)
        player.setPosition({levelRight - pb.size.x, pb.position.y});
}
void Level::resetEnemies()
{
    for (auto &enemy : enemies)
        enemy.reset();
}

void Level::resetCollectibles()
{
    for (auto &collectible : collectibles)
        collectible.reset();
}

void Level::createEnemies()
{
    enemies.emplace_back(Vector2f(400.f, 480.f), 350.f, 550.f);
    enemies.emplace_back(Vector2f(900.f, 290.f), 850.f, 1050.f);
}

void Level::createCollectibles()
{
    collectibles.emplace_back(Vector2f(300.f, 450.f));
    collectibles.emplace_back(Vector2f(600.f, 350.f), 20);
    collectibles.emplace_back(Vector2f(1000.f, 280.f));
}

void Level::updateEnemies(float deltaTime)
{
    for (auto& enemy : enemies)
        enemy.update(deltaTime);
}

void Level::updateCollectibles(float deltaTime)
{
    for (auto& collectible : collectibles)
        collectible.update(deltaTime);
}

void Level::drawEnemies(RenderWindow& window)
{
    for (auto& enemy : enemies)
        enemy.draw(window);
}

void Level::drawCollectibles(RenderWindow& window)
{
    for (auto& collectible : collectibles)
        collectible.draw(window);
}

vector<Enemy>& Level::getEnemies()
{
    return enemies;
}

vector<Collectible>& Level::getCollectibles()
{
    return collectibles;
}