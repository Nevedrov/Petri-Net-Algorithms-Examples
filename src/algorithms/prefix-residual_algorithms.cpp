#include "algorithms/invariants_algorithms.hpp"

std::vector<tokens> vec_max(const std::vector<tokens>& first, const std::vector<tokens>& second) {
    std::vector<tokens> result;
    result.reserve(first.size());

    for (size_t i = 0u; i < first.size(); ++i) {
        result[i] = std::max(first[i], second[i]);
    }

    return result;
}

std::vector<tokens> positive_vec_diff(const std::vector<tokens>& first, const std::vector<tokens>& second) {
    std::vector<tokens> result;
    result.reserve(first.size());

    for (size_t i = 0u; i < first.size(); ++i) {
        result[i] = (first[i] > second[i]) ? first[i] - second[i] : 0;
    }

    return result;
}

std::vector<tokens>& add(std::vector<tokens>& first, const std::vector<tokens>& second) {
    for (size_t i = 0u; i < first.size(); ++i) {
        first[i] += second[i];
    }

    return first;
}

std::pair<prefix_t, residual_t> find_prefix_and_residual(const PetriNetMVP& net, const t_i_sequence& sequence) {
    size_t i(0u);
    prefix_t prefix = net.get_prefix(sequence[i]);
    residual_t residual = net.get_residual(sequence[i++]);
    for (const auto& transition_index : sequence) {
        add(prefix, positive_vec_diff(net.get_prefix(transition_index), residual));
        auto&& transition_residual = net.get_residual(transition_index);
        add(transition_residual, positive_vec_diff(residual, net.get_prefix(transition_index)));
        residual = std::move(transition_residual);
    }

    return {prefix, residual};
}

bool vec_equality(const std::vector<tokens>& first, const std::vector<tokens>& second) {
    for (size_t i = 0u; i < first.size(); ++i) {
        if (first[i] != second[i]) {
            return false;
        }
    }
    return true;
}

bool vec_contains(const std::vector<tokens>& first, const std::vector<tokens>& second) {
    for (size_t i = 0u; i < first.size(); ++i) {
        if (first[i] >= second[i]) {
            return false;
        }
    }
    return true;
}

bool is_reachable(const LabeledPetriNetMVP &net, const t_i_sequence &sequence) {
    const auto [prefix, residual] = find_prefix_and_residual(net, sequence);
    return vec_contains(net.get_marking(), prefix);
}

bool is_repeatable(const LabeledPetriNetMVP &net, const t_i_sequence &sequence) {
    const auto [prefix, residual] = find_prefix_and_residual(net, sequence);
    return vec_contains(net.get_marking(), prefix) && vec_contains(residual, prefix);
}

bool is_stationary_repeatable(const LabeledPetriNetMVP &net, const t_i_sequence &sequence) {
    const auto [prefix, residual] = find_prefix_and_residual(net, sequence);
    return vec_contains(net.get_marking(), prefix) && vec_equality(residual, prefix);
}