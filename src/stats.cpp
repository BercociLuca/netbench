#include "netbench/stats.h"
#include <vector>  
#include <numeric>
#include <optional>
#include <algorithm> 

namespace netbench {

    std::optional<double> average(const std::vector<double>& v){
        if(v.empty())
            return std::nullopt;
        
        return std::accumulate(v.begin(), v.end(), 0.0)/static_cast<double>(v.size());
    }

    std::optional<double> min(const std::vector<double>& v){
        if(v.empty())
            return std::nullopt;

        return *std::min_element(v.begin(), v.end());
    }

    std::optional<double> max(const std::vector<double>& v){
        if(v.empty())
            return std::nullopt;

        return *std::max_element(v.begin(), v.end());
    }

    std::optional<double> percentile(std::vector<double> v, double p){
        if(v.empty() || p<0 || p>1)
            return std::nullopt;
        
        size_t idx = std::min(static_cast<size_t>(p * v.size()), v.size()-1);
        std::nth_element(v.begin(), v.begin() + idx, v.end());

        return v[idx];
    }

}