#include <SFML/Graphics.hpp>
#include <SFML/Graphics/Color.hpp>
#include <SFML/Graphics/Rect.hpp>
#include <SFML/System/Vector2.hpp>

#include <cmath>
#include <iostream>

#include "game.hpp"

#define MAX_SPEED 250
#define ACCELERATION 10
#define DECELERATION 1.0005

#define ENEMIES 100
#define ENEMY_SPACING 20

Game game;
auto& player = game.player;
auto& enemies = game.enemies;

void reset() {
    player.set_position({1000, 1000});
    for (size_t i = 0; i < enemies.size(); ++i)
        enemies[i].set_position({static_cast<float>(i * ENEMY_SPACING), /*static_cast<float>(i * ENEMY_SPACING)*/ 0});
}

int main(int argc, char* argv[]) {
    sf::RenderWindow window(
        sf::VideoMode({1920, 1080}),
        "game"
    );

    auto view = window.getDefaultView();

    window.setView(view);

    sf::Vector2<float> velocity;

    for (size_t i = 0; i < ENEMIES; ++i)
        enemies.emplace_back();

    reset();

    sf::Clock clock;

    while (window.isOpen()) {
        while (const std::optional event = window.pollEvent()) {
            if (const auto* resized = event->getIf<sf::Event::Resized>()) {
                sf::FloatRect visible({0, 0}, sf::Vector2<float>(resized->size));
                view = sf::View(visible);
            }
            if (event->is<sf::Event::Closed>())
                window.close();
        }

        sf::Time dt = clock.restart();

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::R))
            reset();

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W))
            velocity.y -= ACCELERATION * (1 + dt.asSeconds());
        else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S))
            velocity.y += ACCELERATION * (1 + dt.asSeconds());
        else
            velocity.y /= DECELERATION * (1 + dt.asSeconds());
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A))
            velocity.x -= ACCELERATION * (1 + dt.asSeconds());
        else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D))
            velocity.x += ACCELERATION * (1 + dt.asSeconds());
        else
            velocity.x /= DECELERATION * (1 + dt.asSeconds());
        if (std::abs(velocity.x) > MAX_SPEED)
            velocity.x = velocity.x / std::abs(velocity.x) * MAX_SPEED;
        if (std::abs(velocity.y) > MAX_SPEED)
            velocity.y = velocity.y / std::abs(velocity.y) * MAX_SPEED;

        player.translate(velocity);

        player.update(dt.asSeconds());

        view.setCenter(player.get_position());

        for (size_t i = 0; i < enemies.size(); ++i) {
            enemies[i].seek(player);
            enemies[i].update(dt.asSeconds());
        }

        for (size_t i = 0; i < enemies.size(); ++i) {
            for (size_t j = i + 1; j < enemies.size(); ++j)
                separate(enemies[i], enemies[j], 0.5f);
            separate(player, enemies[i], 0.0f);
        }

        window.clear();
        window.setView(view);
        player.draw(window);
        for (size_t i = 0; i < enemies.size(); ++i)
            enemies[i].draw(window);
        window.display();
    }
}
