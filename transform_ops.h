#pragma once

#include <vector>
#include <execution>
#include <numeric>
#include <functional>

inline double transform_value(double x) {
    return x * x + 1.0;
}

double transform_reduce_no_policy(const std::vector<double>& data);

template <typename ExecPolicy>
double transform_reduce_with_policy(ExecPolicy&& policy, const std::vector<double>& data) {
    return std::transform_reduce(
        std::forward<ExecPolicy>(policy),
        data.begin(), data.end(),
        0.0,
        std::plus<>(),
        [](double x) { return transform_value(x); }
    );
}

double custom_parallel_transform_reduce(const std::vector<double>& data, std::size_t K);
