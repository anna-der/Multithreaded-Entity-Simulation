#pragma once
#include <SFML/Graphics.hpp>
#include <string>

class Figure {
public:
    virtual ~Figure() = default;

    virtual void         draw(sf::RenderWindow& w) = 0;
    virtual std::string  typeName()                const = 0;
    virtual sf::Vector2f getCenter()               const = 0;
    virtual void         setCenter(sf::Vector2f p) = 0;
    virtual sf::Color    getColor()                const = 0;
    virtual void         setColor(sf::Color c) = 0;

    int id{ 0 };
};