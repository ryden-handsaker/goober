#pragma once

#include "entity.hpp"

// share denotes how much a and b will split difference (0 means a will not be moved)
inline void separate(Entity& a, Entity& b, float share) {
    sf::Vector2f difference = b.get_position() - a.get_position();
    float min_dist = a.get_radius() + b.get_radius();
    float distance = difference.length();
    if (distance >= min_dist)
        return;

    sf::Vector2f direction = distance > 0 ? difference / distance : sf::Vector2f{1, 0};
    float overlap = min_dist - distance;
    a.move(-direction * (overlap * share));
    b.move(direction * (overlap * (1 - share)));
}

struct Game {
    std::vector<Enemy> enemies;
    Player player;
};
