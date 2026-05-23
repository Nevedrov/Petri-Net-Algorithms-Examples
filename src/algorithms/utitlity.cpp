#include "algorithms/utility.hpp"

std::vector<tokens_t> vec_max(const std::vector<tokens_t>& first, const std::vector<tokens_t>& second) {
    std::vector<tokens_t> result;
    result.resize(first.size(), 0);

    for (size_t i = 0u; i < first.size(); ++i) {
        result[i] = std::max(first[i], second[i]);
    }

    return result;
}

std::vector<tokens_t> vec_min(const std::vector<tokens_t>& first, const std::vector<tokens_t>& second) {
    std::vector<tokens_t> result;
    result.resize(first.size(), 0);

    for (size_t i = 0u; i < first.size(); ++i) {
        result[i] = std::min(first[i], second[i]);
    }

    return result;
}

std::vector<tokens_t> positive_vec_diff(const std::vector<tokens_t>& first, const std::vector<tokens_t>& second) {
    std::vector<tokens_t> result;
    result.resize(first.size(), 0);

    for (size_t i = 0u; i < first.size(); ++i) {
        result[i] = (first[i] > second[i]) ? first[i] - second[i] : 0;
    }

    return result;
}

bool vec_equality(const std::vector<tokens_t>& first, const std::vector<tokens_t>& second) {
    for (size_t i = 0u; i < first.size(); ++i) {
        if (first[i] != second[i]) {
            return false;
        }
    }
    return true;
}

bool vec_contains(const std::vector<tokens_t>& first, const std::vector<tokens_t>& second) {
    for (size_t i = 0u; i < first.size(); ++i) {
        if (first[i] < second[i]) {
            return false;
        }
    }
    return true;
}