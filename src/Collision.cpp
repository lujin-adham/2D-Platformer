
#include "Collision.h"

bool Collision::checkCollision(Player& player, Enemy& enemy)
{
    return player.getBounds().findIntersection(enemy.getBounds()).has_value();
}

void Collision::handleCollision(Player& player, Enemy& enemy)
{
    if (checkCollision(player, enemy))
    {
        player.takeDamage(10);
    }
}

void Collision::collectItems(
    Player& player,
    std::vector<Collectible>& collectibles,
    Score& score)
{
    for (auto& item : collectibles)
    {
        if (!item.isCollected())
        {
            if (player.getBounds().findIntersection(item.getBounds()).has_value())
            {
                if (item.collect())
                {
                    score.addPoints(item.getValue());
                }
            }
        }
    }
}
