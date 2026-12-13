#include "Platform.h"
#include "Constants.h"

Platform::Platform(float x, float y, float width, float height)
{
    block.setSize({width, height});
    block.setPosition({x, y});
    block.setFillColor(Color(72, 48, 34));
    grass.setSize({width, GRASS_HEIGHT});
    grass.setPosition({x, y});
    grass.setFillColor(Color(58, 125, 68));
    platformT.loadFromFile("assets/textures/Tiles/grass_terrain.png");
}
void Platform::draw(RenderWindow &window)
{
        // The platform is built from 16x16 tiles of the terrain sheet, drawn at 2x (= TILE_SIZE)
    FloatRect bounds = block.getGlobalBounds();
    int cols = static_cast<int>(std::ceil(bounds.size.x / TILE_SIZE));
    int rows = static_cast<int>(std::ceil(bounds.size.y / TILE_SIZE));
    if (cols < 1 || rows < 1 || platformT.getSize().x == 0)
    {
        // texture missing -> fall back to the plain coloured shapes so something is always visible
        window.draw(block);
        window.draw(grass);
        return;
    }
    float scale = TILE_SIZE / TILESET_TILE_SIZE;
    int ts = static_cast<int>(TILESET_TILE_SIZE);
    Sprite tile(platformT);
    tile.setScale({scale, scale});
    for (int r = 0; r < rows; r++)
    {
        // sheet row: 0 = top edge, 1 = middle, 2 = bottom edge, 3 = thin 1-tile slab
        int tr = (rows == 1) ? 3 : (r == 0 ? 0 : (r == rows - 1 ? 2 : 1));
        for (int c = 0; c < cols; c++)
        {
            // sheet column: 0 = left edge, 1 = middle, 2 = right edge, 3 = single column
            int tc = (cols == 1) ? 3 : (c == 0 ? 0 : (c == cols - 1 ? 2 : 1));
            tile.setTextureRect(IntRect({tc * ts, tr * ts}, {ts, ts}));
            tile.setPosition({bounds.position.x + c * TILE_SIZE, bounds.position.y + r * TILE_SIZE});
            window.draw(tile);
        }
    }
}
FloatRect Platform::getBounds()
{
    return block.getGlobalBounds();
}