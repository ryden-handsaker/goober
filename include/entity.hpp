#pragma once

#include <SFML/Graphics/CircleShape.hpp>
#include <SFML/Graphics/Color.hpp>
#include <SFML/Graphics/Rect.hpp>
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/System/Vector2.hpp>

#include <cstdlib>
#include <algorithm>

class Entity {
protected:
    static constexpr float radius = 10;

    sf::Vector2<float> m_velocity;
    sf::CircleShape m_shape;

    explicit Entity() {
        m_shape.setRadius(radius);
        m_shape.setOrigin({radius, radius});
    }
public:
    void update(float dt) {
        m_shape.move(m_velocity * dt);
    }

    void draw(sf::RenderWindow& window) const {
        window.draw(m_shape);
    }

    sf::Vector2<float> get_position() const {
        return m_shape.getPosition();
    }

    void set_position(sf::Vector2<float> position) {
        m_shape.setPosition(position);
    }

    void move(sf::Vector2<float> offset) {
        m_shape.move(offset);
    }

    float get_radius() const {
        return m_shape.getRadius();
    }
};

class Enemy : public Entity {
private:
    static constexpr float follow_speed = 100;
public:
    Enemy() : Entity() {
        m_shape.setFillColor(sf::Color::Red);
    }

    void seek(const Entity& entity) {
        m_velocity = (entity.get_position() - m_shape.getPosition()).normalized() * follow_speed;
    }
};

class Player : public Entity {
private:
    sf::Vector2<float> normalized(sf::Vector2<float>& input) {
        auto length = input.length();
        if (length == 0)
            return {0, 0};
        auto scale = std::max(std::abs(input.x), std::abs(input.y)) / length;
        return {input.x * scale, input.y * scale};
    }
public:
    Player() : Entity() {
        m_shape.setFillColor(sf::Color::Green);
    }

    void translate(sf::Vector2<float>& input) {
        m_velocity = normalized(input);
    }
};
