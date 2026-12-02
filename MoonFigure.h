#pragma once
#include "Figure.h"
#include <SFML/Graphics.hpp>

class MoonFigure : public Figure {
    sf::CircleShape shape_;
public:
    explicit MoonFigure(sf::Vector2f center, sf::Color c = sf::Color::Yellow) {
        shape_.setRadius(28.f);
        shape_.setOrigin(28.f, 28.f);
        shape_.setFillColor(c);
        shape_.setPosition(center);
    }
    void         draw(sf::RenderWindow& w) override { w.draw(shape_); }
    std::string  typeName()                const override { return "Moon"; }
    sf::Vector2f getCenter()               const override { return shape_.getPosition(); }
    void         setCenter(sf::Vector2f p)       override { shape_.setPosition(p); }
    sf::Color    getColor()                const override { return shape_.getFillColor(); }
    void         setColor(sf::Color c)           override { shape_.setFillColor(c); }
};
