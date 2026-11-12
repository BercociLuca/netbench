#include "netbench/stats.h"
#include <vector>  
#include <numeric>
#include <optional>

std::optional<double> average(const std::vector<double>& v){
    if(v.empty())
        return std::nullopt;
    
    return std::accumulate(v.begin(), v.end(), 0.0)/static_cast<double>(v.size());
}