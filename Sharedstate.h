#pragma once
#include "Figure.h"

#include <atomic>
#include <condition_variable>
#include <memory>
#include <mutex>
#include <vector>

struct FigureEntry {
    std::shared_ptr<Figure> figure;
    std::weak_ptr<Figure>   target;
    bool                    collided{ false };
};

struct SharedState {
    std::vector<FigureEntry> entries;
    std::mutex               mtx;
    std::condition_variable  cvRemove;
    std::atomic<bool>        running{ true };
};
