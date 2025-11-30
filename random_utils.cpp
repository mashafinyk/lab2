#include "random_utils.h"

void fill_random(std::vector<double>& data, std::mt19937_64& rng) {
    std::uniform_real_distribution<double> dist(-1000.0, 1000.0);
    for (auto& x : data) x = dist(rng);
}
