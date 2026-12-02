#include "HUD.h"
#include "Threads.h"
#include "SharedState.h"

#include <SFML/Graphics.hpp>
#include <cmath>
#include <mutex>
#include <thread>


static void drawArrow(sf::RenderWindow& w,
    sf::Vector2f from, sf::Vector2f to,
    sf::Color color)
{
    sf::Vertex line[2] = {
        sf::Vertex{ from, color },
        sf::Vertex{ to,   color }
    };
    w.draw(line, 2, sf::Lines);

    sf::Vector2f dir = to - from;
    float d = std::sqrt(dir.x * dir.x + dir.y * dir.y);
    if (d < 1.f) return;
    dir /= d;
    sf::Vector2f perp{ -dir.y, dir.x };

    sf::ConvexShape tip;
    tip.setPointCount(3);
    tip.setPoint(0, to);
    tip.setPoint(1, to - dir * 10.f + perp * 5.f);
    tip.setPoint(2, to - dir * 10.f - perp * 5.f);
    tip.setFillColor(color);
    w.draw(tip);
}


int main()
{
    sf::RenderWindow window(
        sf::VideoMode(WIN_W, WIN_H),
        "Multithreaded Figure Simulation",
        sf::Style::Titlebar | sf::Style::Close);
    window.setFramerateLimit(static_cast<unsigned>(TARGET_FPS));

    SharedState state;
    HUD hud;

    
    std::thread spawnThread = makeSpawnThread(state);
    std::thread targetThread = makeTargetThread(state);
    std::thread moveThread = makeMoveThread(state);
    std::thread removeThread = makeRemoveThread(state);

    bool showArrows = true;

    
    while (window.isOpen()) {
        sf::Event ev;
        while (window.pollEvent(ev)) {
            if (ev.type == sf::Event::Closed)
                window.close();

            if (ev.type == sf::Event::KeyPressed) {
                if (ev.key.code == sf::Keyboard::Escape)
                    window.close();

                
                if (ev.key.code == sf::Keyboard::R) {
                    std::lock_guard<std::mutex> lk(state.mtx);
                    state.entries.clear();
                }
                
                if (ev.key.code == sf::Keyboard::A)
                    showArrows = !showArrows;
            }
        }

        window.clear(sf::Color(10, 10, 30));

        {
            std::lock_guard<std::mutex> lk(state.mtx);

            
            if (showArrows) {
                for (auto& entry : state.entries) {
                    auto tgt = entry.target.lock();
                    if (tgt) {
                        sf::Color ac = entry.figure->getColor();
                        ac.a = 120;
                        drawArrow(window,
                            entry.figure->getCenter(),
                            tgt->getCenter(), ac);
                    }
                }
            }

            
            for (auto& entry : state.entries)
                entry.figure->draw(window);

            hud.update(static_cast<int>(state.entries.size()));
        }

        hud.draw(window);
        window.display();
    }

   
    state.running.store(false);
    state.cvRemove.notify_all();

    spawnThread.join();
    targetThread.join();
    moveThread.join();
    removeThread.join();

    return 0;
}