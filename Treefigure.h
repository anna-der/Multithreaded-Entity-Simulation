#pragma once
#include "Figure.h"
#include <SFML/Graphics.hpp>

class TreeFigure : public Figure {
    sf::ConvexShape shape_;
public:
    explicit TreeFigure(sf::Vector2f center, sf::Color c = sf::Color(0, 100, 30)) {
        shape_.setPointCount(3);
        shape_.setPoint(0, { 0.f, -35.f });
        shape_.setPoint(1, { -28.f, 25.f });
        shape_.setPoint(2, { 28.f, 25.f });
        shape_.setFillColor(c);
        shape_.setPosition(center);
    }
    void         draw(sf::RenderWindow& w) override { w.draw(shape_); }
    std::string  typeName()                const override { return "Tree"; }
    sf::Vector2f getCenter()               const override { return shape_.getPosition(); }
    void         setCenter(sf::Vector2f p)       override { shape_.setPosition(p); }
    sf::Color    getColor()                const override { return shape_.getFillColor(); }
    void         setColor(sf::Color c)           override { shape_.setFillColor(c); }
};