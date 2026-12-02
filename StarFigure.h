#pragma once
#include "Figure.h"
#include <SFML/Graphics.hpp>

class StarFigure : public Figure {
    sf::CircleShape shape_;
public:
    explicit StarFigure(sf::Vector2f center, sf::Color c = sf::Color::White) {
        shape_.setRadius(22.f);
        shape_.setPointCount(5);
        shape_.setOrigin(22.f, 22.f);
        shape_.setFillColor(c);
        shape_.setPosition(center);
        shape_.setRotation(270.f);
    }
    void         draw(sf::RenderWindow& w) override { w.draw(shape_); }
    std::string  typeName()                const override { return "Star"; }
    sf::Vector2f getCenter()               const override { return shape_.getPosition(); }
    void         setCenter(sf::Vector2f p)       override { shape_.setPosition(p); }
    sf::Color    getColor()                const override { return shape_.getFillColor(); }
    void         setColor(sf::Color c)           override { shape_.setFillColor(c); }
};