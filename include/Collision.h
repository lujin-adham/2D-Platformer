#ifndef COLLISION_H
#define COLLISION_H

#include "Player.h"
#include "Enemy.h"
#include "Collectible.h"
#include "Score.h"
#include <vector>
class Collision
{
public:
    static bool checkCollision(Player& player, Enemy& enemy);
    static void handleCollision(Player& player, Enemy& enemy);

    static void collectItems(
        Player& player,
        std::vector<Collectible>& collectibles,
        Score& score
    );
};

#endif
