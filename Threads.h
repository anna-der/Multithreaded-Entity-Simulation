#pragma once
#include "SharedState.h"
#include "FigureFactory.h"

#include <chrono>
#include <cmath>
#include <thread>

static constexpr int   WIN_W = 900;
static constexpr int   WIN_H = 650;
static constexpr int   MAX_FIGURES = 10;
static constexpr float SPAWN_SEC = 0.6f;
static constexpr float MOVE_SPEED = 80.f;
static constexpr float COLLIDE_DIST = 30.f;
static constexpr float TARGET_FPS = 60.f;

inline std::thread makeSpawnThread(SharedState& state) {
    return std::thread([&state]() {
        while (state.running.load()) {
            auto deadline = std::chrono::steady_clock::now()
                + std::chrono::milliseconds(
                    static_cast<int>(SPAWN_SEC * 1000.f));
            while (state.running.load() &&
                std::chrono::steady_clock::now() < deadline)
                std::this_thread::sleep_for(std::chrono::milliseconds(50));

            if (!state.running.load()) break;

            std::lock_guard<std::mutex> lock(state.mtx);
            if (static_cast<int>(state.entries.size()) >= MAX_FIGURES)
                continue;

            sf::Vector2f pos{
                randF(50.f, static_cast<float>(WIN_W - 50)),
                randF(50.f, static_cast<float>(WIN_H - 50))
            };
            FigureEntry entry;
            entry.figure = makeFigure(pos);
            state.entries.push_back(std::move(entry));
        }
        });
}

inline std::thread makeTargetThread(SharedState& state) {
    return std::thread([&state]() {
        while (state.running.load()) {
            std::this_thread::sleep_for(std::chrono::milliseconds(200));
            if (!state.running.load()) break;

            std::lock_guard<std::mutex> lock(state.mtx);

            for (auto& entry : state.entries) {
                if (entry.collided) continue;
                if (entry.target.expired()) {
                    std::vector<std::shared_ptr<Figure>> candidates;
                    for (auto& other : state.entries) {
                        if (other.figure == entry.figure) continue;
                        if (other.collided)               continue;
                        candidates.push_back(other.figure);
                    }
                    if (!candidates.empty()) {
                        int idx = randI(0, static_cast<int>(candidates.size()) - 1);
                        entry.target = candidates[idx];
                    }
                }
            }
        }
        });
}

inline std::thread makeMoveThread(SharedState& state) {
    return std::thread([&state]() {
        using Clock = std::chrono::steady_clock;
        auto prev = Clock::now();

        while (state.running.load()) {
            auto  now = Clock::now();
            float dt = std::chrono::duration<float>(now - prev).count();
            prev = now;
            dt = std::min(dt, 0.05f);

            {
                std::lock_guard<std::mutex> lock(state.mtx);

                for (auto& entry : state.entries) {
                    if (entry.collided) continue;

                    auto targetPtr = entry.target.lock();
                    if (!targetPtr) continue;

                    sf::Vector2f myPos = entry.figure->getCenter();
                    sf::Vector2f tgtPos = targetPtr->getCenter();
                    sf::Vector2f dir = tgtPos - myPos;
                    float        d = std::sqrt(dir.x * dir.x + dir.y * dir.y);

                    if (d < COLLIDE_DIST) {
                        entry.collided = true;
                        for (auto& other : state.entries) {
                            if (other.figure == targetPtr) {
                                other.collided = true;
                                break;
                            }
                        }
                        state.cvRemove.notify_one();
                        continue;
                    }

                    dir /= d;
                    entry.figure->setCenter(myPos + dir * (MOVE_SPEED * dt));
                }
            }

            std::this_thread::sleep_for(
                std::chrono::milliseconds(static_cast<int>(1000.f / TARGET_FPS)));
        }
        });
}

inline std::thread makeRemoveThread(SharedState& state) {
    return std::thread([&state]() {
        while (state.running.load()) {
            std::unique_lock<std::mutex> lock(state.mtx);
            state.cvRemove.wait_for(lock, std::chrono::milliseconds(100));
            if (!state.running.load()) break;

            auto it = state.entries.begin();
            while (it != state.entries.end()) {
                if (it->collided)
                    it = state.entries.erase(it);
                else
                    ++it;
            }
        }
        });
}