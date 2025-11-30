#pragma once

#include <chrono>
#include <limits>

using Clock = std::chrono::high_resolution_clock;
using ms = std::chrono::duration<double, std::milli>;

template <typename Func, typename Result>
double measure_ms(Func&& func, Result& result, int repeats = 3) {
    double best = std::numeric_limits<double>::max();

    for (int i = 0; i < repeats; ++i) {
        auto t1 = Clock::now();
        Result tmp = func();
        auto t2 = Clock::now();

        result = tmp;
        double elapsed = std::chrono::duration_cast<ms>(t2 - t1).count();
        if (elapsed < best) best = elapsed;
    }
    return best;
}
