#ifndef LEVEL_H
#define LEVEL_H
#include <SFML/Graphics.hpp>
#include "Platform.h"
#include "Player.h"
#include "Enemy.h"
#include "Collectible.h"
#include <vector>
using namespace sf;
using namespace std;
class Level
{
private:
    vector<Platform>platforms;
    FloatRect levelbounds;
    // background: 5 images, from the farthest (sky) to the nearest (grass)
    Texture sky, trees, hills, nearHills, grass;
    // decorations (no collision)
    Texture treeT, bushT, flowerT, tallGrassT, stoneT;
    Vector2f playerStart;
    vector<Enemy> enemies;
    vector<Collectible> collectibles;
public:
    Level(vector<Platform>p, FloatRect Lbounds, Vector2f Pstart);
    void draw(RenderWindow&window);
    void drawLayer(RenderWindow&window, Texture& texture, float speed, float yOffset);
    void drawProp(RenderWindow&window, Texture& texture, float x, float bottomY);
    vector<Platform>& getPlatforms();
    Vector2f getPlayerStart();
    FloatRect getLevelBounds();
    bool checkCollision(FloatRect platformBounds,FloatRect playerBounds);
    void solveCollision(Player& player);
    void createEnemies();
    void createCollectibles();
    void updateEnemies(float deltaTime);
    void updateCollectibles(float deltaTime);
    void drawEnemies(RenderWindow& window);
    void drawCollectibles(RenderWindow& window);
    vector<Enemy>& getEnemies();
    vector<Collectible>& getCollectibles();
    void resetEnemies();
    void resetCollectibles();
};
#endif