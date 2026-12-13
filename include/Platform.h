#ifndef PLATFORM_H
#define PLATFORM_H
#include <SFML/Graphics.hpp>
using namespace sf;
using namespace std;
class Platform
{
private:
    RectangleShape block;
    RectangleShape grass;
    Texture platformT;
public:
    Platform(float x, float y, float width, float height);
    void draw (RenderWindow &Window);
    FloatRect getBounds();
};
#endif