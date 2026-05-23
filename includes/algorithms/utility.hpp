#ifndef PETRINETTOOLS_UTILITY_HPP
#define PETRINETTOOLS_UTILITY_HPP

#include <vector>
#include <ranges>
#include <type_traits>

#include "representation/PetriNet.hpp"

std::vector<tokens_t> vec_max(const std::vector<tokens_t>& first, const std::vector<tokens_t>& second);

std::vector<tokens_t> vec_min(const std::vector<tokens_t>& first, const std::vector<tokens_t>& second);

std::vector<tokens_t> positive_vec_diff(const std::vector<tokens_t>& first, const std::vector<tokens_t>& second);

template<typename T, typename U>
std::vector<T>& vec_add(std::vector<T>& first, const std::vector<U>& second) {
    for (size_t i = 0u; i < first.size(); ++i) {
        first[i] += second[i];
    }

    return first;
}

template <typename T1, typename T2>
std::vector<__int32> vec_sub(const std::vector<T1>& v1, const std::vector<T2>& v2) {
    auto view = std::views::zip_transform(std::minus<>{}, v1, v2);
    return std::vector<__int32>(view.begin(), view.end());
}

bool vec_equality(const std::vector<tokens_t>& first, const std::vector<tokens_t>& second);

bool vec_contains(const std::vector<tokens_t>& first, const std::vector<tokens_t>& second);

#endif //PETRINETTOOLS_UTILITY_HPP
