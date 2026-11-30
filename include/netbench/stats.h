#pragma once
#include <vector>
#include <optional>

namespace netbench {
    std::optional<double> average(const std::vector<double>& v);

    std::optional<double> min(const std::vector<double>& v);

    std::optional<double> max(const std::vector<double>& v);
    
    std::optional<double> percentile(std::vector<double> v, double p);
}
