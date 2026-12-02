#pragma once
#include "Figure.h"
#include "MoonFigure.h"
#include "CrownFigure.h"
#include "TreeFigure.h"
#include "StarFigure.h"
#include "CatFigure.h"

#include <memory>
#include <random>
#include <vector>

inline std::mt19937& rng() {
    thread_local std::mt19937 gen{ std::random_device{}() };
    return gen;
}
inline float randF(float lo, float hi) {
    return std::uniform_real_distribution<float>{ lo, hi }(rng());
}
inline int randI(int lo, int hi) {
    return std::uniform_int_distribution<int>{ lo, hi }(rng());
}
inline int& nextId() {
    static int id = 1;
    return id;
}

inline std::shared_ptr<Figure> makeFigure(sf::Vector2f pos) {
    static const std::vector<sf::Color> palette = {
        sf::Color::Yellow,        sf::Color::Cyan,
        sf::Color::Magenta,       sf::Color(255, 128,   0),
        sf::Color(100, 220, 255), sf::Color(200, 255, 100),
        sf::Color(255, 100, 100)
    };
    sf::Color c = palette[randI(0, static_cast<int>(palette.size()) - 1)];

    std::shared_ptr<Figure> fig;
    switch (randI(0, 4)) {
    case 0:  fig = std::make_shared<MoonFigure>(pos, c); break;
    case 1:  fig = std::make_shared<CrownFigure>(pos, c); break;
    case 2:  fig = std::make_shared<TreeFigure>(pos, c); break;
    case 3:  fig = std::make_shared<StarFigure>(pos, c); break;
    default: fig = std::make_shared<CatFigure>(pos, c); break;
    }
    fig->id = nextId()++;
    return fig;
}