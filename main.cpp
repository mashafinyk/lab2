// Лабораторна робота 2, варіант 7, Фіник Марії
// Компілятор: MSVC 19.x /std:c++20 

#include <iostream>
#include <iomanip>
#include <vector>
#include <thread>
#include <algorithm>
#include <numeric>
#include <execution>

#include "timing.h"
#include "transform_ops.h"
#include "random_utils.h"

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cout << "Lab Work: Performance Study of std::transform_reduce (Variant 7)\n";
    cout << "Compiler: MSVC 19.x /std:c++20, Release mode\n\n";

    const vector<size_t> sizes = {
        100'000,
        1'000'000,
        5'000'000
    };

    mt19937_64 rng(42);

    cout << "=== EXPERIMENT 1-2: std::transform_reduce with execution policies ===\n\n";

    for (size_t n : sizes) {
        vector<double> data(n);
        fill_random(data, rng);

        cout << "Sequence size N = " << n << "\n";

        double res0 = 0, res1 = 0, res2 = 0, res3 = 0;

        double t0 = measure_ms([&]() { return transform_reduce_no_policy(data); }, res0);
        double t1 = measure_ms([&]() { return transform_reduce_with_policy(std::execution::seq, data); }, res1);
        double t2 = measure_ms([&]() { return transform_reduce_with_policy(std::execution::par, data); }, res2);
        double t3 = measure_ms([&]() { return transform_reduce_with_policy(std::execution::par_unseq, data); }, res3);

        cout << fixed << setprecision(3);
        cout << "  no policy            : " << setw(10) << t0 << " ms, result = " << res0 << "\n";
        cout << "  execution::seq       : " << setw(10) << t1 << " ms, result = " << res1 << "\n";
        cout << "  execution::par       : " << setw(10) << t2 << " ms, result = " << res2 << "\n";
        cout << "  execution::par_unseq : " << setw(10) << t3 << " ms, result = " << res3 << "\n";

        auto eq = [](double a, double b) { return fabs(a - b) < 1e-6 * (1 + max(fabs(a), fabs(b))); };
        cout << "  result consistency   : "
            << ((eq(res0, res1) && eq(res0, res2) && eq(res0, res3)) ? "OK" : "WARNING") << "\n\n";
    }

    cout << "\n=== EXPERIMENT 3: Custom Parallel Algorithm (K-chunks) ===\n\n";

    unsigned int hw = thread::hardware_concurrency();
    if (hw == 0) hw = 4;

    cout << "Detected hardware threads = " << hw << "\n\n";

    for (size_t n : sizes) {
        vector<double> data(n);
        fill_random(data, rng);

        cout << "Sequence size N = " << n << "\n";
        cout << "K\tThreads\tTime_ms\n";

        size_t maxK = min(n, hw * 4ULL);

        double best_time = numeric_limits<double>::max();
        size_t bestK = 1;
        double bestRes = 0;

        for (size_t K = 1; K <= maxK; ++K) {
            double resK = 0;
            double tK = measure_ms([&]() { return custom_parallel_transform_reduce(data, K); }, resK);

            cout << K << "\t" << K << "\t" << fixed << setprecision(3) << tK << "\n";

            if (tK < best_time) {
                best_time = tK;
                bestK = K;
                bestRes = resK;
            }
        }

        cout << "\nBest K = " << bestK << ", time = " << best_time << " ms\n";
        cout << "K / hardware_threads = " << (double(bestK) / hw) << "\n";
        cout << "Result at best K = " << bestRes << "\n\n";
    }

    cout << "=== END OF EXPERIMENTS ===\n";
    cout << "Save output to a text file (e.g. results.txt)\n";

    return 0;
}
