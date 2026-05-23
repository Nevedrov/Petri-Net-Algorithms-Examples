#include "LDSE-solver\utility.hpp"

void substract(std::vector<__int32>& x, const std::vector<__int32>& b_j) {
    for (size_t i = 0; i < x.size(); i++) {
        x[i] -= b_j[i];
    }
}

std::vector<__int32>& multiply(std::vector<__int32>& v, __int32 m) {
    for (__int32 & i : v) {
        i *= m;
    }
    return v;
}

std::vector<__int32> sum(const std::vector<__int32>& a, const std::vector<__int32>& b) {
    std::vector<__int32> result;
    for (size_t i = 0u; i < a.size(); i++) {
        result.push_back(a[i] + b[i]);
    }
    return result;
}