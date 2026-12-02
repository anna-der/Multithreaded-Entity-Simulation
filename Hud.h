#pragma once
#include "Threads.h"
#include <SFML/Graphics.hpp>
#include <string>
#include <vector>

class HUD {
    sf::Font font_;
    sf::Text statusText_, helpText_;
    sf::RectangleShape panel_;
    bool fontLoaded_{ false };
public:
    HUD() {
        const std::vector<std::string> paths = {
            "C:/Windows/Fonts/arial.ttf",
            "C:/Windows/Fonts/Arial.ttf",
            "C:/Windows/Fonts/calibri.ttf",
            "C:/Windows/Fonts/segoeui.ttf",
            "C:/Windows/Fonts/tahoma.ttf",
            "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf",
            "/usr/share/fonts/truetype/liberation/LiberationSans-Regular.ttf",
            "/usr/share/fonts/TTF/DejaVuSans.ttf",
            "/System/Library/Fonts/Helvetica.ttc",
            "/System/Library/Fonts/Arial.ttf"
        };
        for (auto& p : paths)
            if (font_.loadFromFile(p)) { fontLoaded_ = true; break; }

        if (fontLoaded_) {
            statusText_.setFont(font_);
            statusText_.setCharacterSize(16);
            statusText_.setFillColor(sf::Color::White);
            statusText_.setPosition(10.f, 10.f);

            helpText_.setFont(font_);
            helpText_.setCharacterSize(13);
            helpText_.setFillColor(sf::Color(200, 200, 200));
            helpText_.setString("[ESC] Quit    [R] Reset figures    [A] Toggle arrows");
            helpText_.setPosition(10.f, static_cast<float>(WIN_H) - 28.f);
        }
        panel_.setSize({ static_cast<float>(WIN_W), 36.f });
        panel_.setFillColor(sf::Color(0, 0, 0, 140));
        panel_.setPosition(0.f, 0.f);
    }

    void update(int count) {
        if (!fontLoaded_) return;
        statusText_.setString(
            "Figures on field: " + std::to_string(count) +
            " / " + std::to_string(MAX_FIGURES));
    }

    void draw(sf::RenderWindow& w) {
        w.draw(panel_);
        if (!fontLoaded_) return;
        w.draw(statusText_);
        w.draw(helpText_);
    }
};