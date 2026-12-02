#pragma once
#include "Figure.h"
#include <SFML/Graphics.hpp>

class CatFigure : public Figure {
    sf::CircleShape    head_, body_;
    sf::ConvexShape    earLeft_, earRight_;
    sf::RectangleShape tail_;
    sf::Color          color_;
    sf::Vector2f       pos_;

    static constexpr float S = 0.4f;

    void rebuild() {
        sf::Vector2f p = pos_;

        tail_.setSize({ 12.f * S, 100.f * S });
        tail_.setFillColor(color_);
        tail_.setPosition(p + sf::Vector2f(15.f * S, 110.f * S));

        body_.setRadius(32.f * S);
        body_.setScale(1.3f, 1.8f);
        body_.setFillColor(color_);
        body_.setPosition(p + sf::Vector2f(-25.f * S, 40.f * S));

        head_.setRadius(24.f * S);
        head_.setFillColor(color_);
        head_.setPosition(p + sf::Vector2f(-20.f * S, 10.f * S));

        earLeft_.setPointCount(3);
        earLeft_.setPoint(0, p + sf::Vector2f(-8.f * S, -7.f * S));
        earLeft_.setPoint(1, p + sf::Vector2f(-20.f * S, 27.f * S));
        earLeft_.setPoint(2, p + sf::Vector2f(6.f * S, 20.f * S));
        earLeft_.setFillColor(color_);

        earRight_.setPointCount(3);
        earRight_.setPoint(0, p + sf::Vector2f(8.f * S, -7.f * S));
        earRight_.setPoint(1, p + sf::Vector2f(-4.f * S, 19.f * S));
        earRight_.setPoint(2, p + sf::Vector2f(20.f * S, 15.f * S));
        earRight_.setFillColor(color_);
    }

public:
    explicit CatFigure(sf::Vector2f pos, sf::Color c = sf::Color(190, 110, 60))
        : color_(c), pos_(pos)
    {
        rebuild();
    }

    void draw(sf::RenderWindow& w) override {
        w.draw(tail_);
        w.draw(body_);
        w.draw(head_);
        w.draw(earLeft_);
        w.draw(earRight_);
    }

    std::string  typeName() const override { return "Cat"; }
    sf::Vector2f getCenter() const override { return pos_; }

    void setCenter(sf::Vector2f p) override {
        pos_ = p;
        rebuild();
    }

    sf::Color getColor() const override { return color_; }

    void setColor(sf::Color c) override {
        color_ = c;
        rebuild();
    }
};