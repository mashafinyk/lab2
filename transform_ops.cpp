#include "transform_ops.h"

#include <thread>
#include <algorithm>

using std::vector;

double transform_reduce_no_policy(const vector<double>& data) {
    return std::transform_reduce(
        data.begin(), data.end(),
        0.0,
        std::plus<>(),
        [](double x) { return transform_value(x); }
    );
}

double custom_parallel_transform_reduce(const vector<double>& data, std::size_t K) {
    const size_t n = data.size();
    if (n == 0) return 0.0;

    if (K == 0) K = 1;
    if (K > n) K = n;

    vector<double> partials(K, 0.0);
    vector<std::thread> threads;
    threads.reserve(K);

    size_t base_chunk = n / K;
    size_t remainder = n % K;

    size_t begin_index = 0;

    for (size_t i = 0; i < K; ++i) {
        size_t chunk_size = base_chunk + (i < remainder ? 1 : 0);
        size_t end_index = begin_index + chunk_size;

        threads.emplace_back([&data, &partials, i, begin_index, end_index]() {
            auto first = data.begin() + static_cast<std::ptrdiff_t>(begin_index);
            auto last = data.begin() + static_cast<std::ptrdiff_t>(end_index);

            partials[i] = std::transform_reduce(
                first, last,
                0.0,
                std::plus<>(),
                [](double x) { return transform_value(x); }
            );
            });

        begin_index = end_index;
    }

    for (auto& t : threads) t.join();

    return std::reduce(partials.begin(), partials.end(), 0.0, std::plus<>());
}
