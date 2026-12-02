#pragma once
#include "Figure.h"
#include <SFML/Graphics.hpp>

class CrownFigure : public Figure {
    sf::RectangleShape shape_;
public:
    explicit CrownFigure(sf::Vector2f center, sf::Color c = sf::Color(0, 140, 0)) {
        shape_.setSize({ 60.f, 50.f });
        shape_.setOrigin(30.f, 25.f);
        shape_.setFillColor(c);
        shape_.setPosition(center);
    }
    void         draw(sf::RenderWindow& w) override { w.draw(shape_); }
    std::string  typeName()                const override { return "Crown"; }
    sf::Vector2f getCenter()               const override { return shape_.getPosition(); }
    void         setCenter(sf::Vector2f p)       override { shape_.setPosition(p); }
    sf::Color    getColor()                const override { return shape_.getFillColor(); }
    void         setColor(sf::Color c)           override { shape_.setFillColor(c); }
};