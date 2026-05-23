#include "algorithms/invariants_algorithms.hpp"
#include "algorithms/utility.hpp"

#include <algorithm>

bool is_zero_vec(std::vector<int>& vec) {
    return std::ranges::all_of(vec.begin(), vec.end(), [](int i) { return i == 0; });
}

t_invariants find_t_invariants_sequences(const LabeledPetriNetMVP& net, const basis_vectors_t& solutions) {
    t_inv_data_vec invariants_with_data;
    auto problem = net.to_problem();
    const auto& marking = net.get_marking();
    for (auto solution : solutions) {
        t_inv_data_vec solution_invariants = {};
        if (is_zero_vec(solution)) {
            break;
        }

        for (size_t i = 0u; i < solutions.size(); ++i) {
            if (solution[i] != 0) {
                solution_invariants.emplace_back(t_i_sequence{i}, net.get_prefix(i), net.get_residual(i));
            }
        }

        while (!is_zero_vec(solution) && !solution_invariants.empty()) {
            t_inv_data_vec current_invariants = {};
            for (size_t i = 0u; i < solutions.size(); ++i) {
                t_inv_data_vec current_i_invariants = {};
                if (solution[i] != 0) {
                    for (auto& invariant : solution_invariants) {
                        auto new_invariant = invariant;
                        auto& [sequence, prefix, residual] = new_invariant;
                        sequence.push_back(i);
                        vec_add(prefix, positive_vec_diff(net.get_prefix(i), residual));
                        if (!vec_contains(marking, prefix)) {
                            break;
                        }
                        auto transition_residual = net.get_residual(i);
                        vec_add(transition_residual, positive_vec_diff(residual, net.get_prefix(i)));
                        residual = std::move(transition_residual);
                        current_i_invariants.push_back(new_invariant);
                    }
                    solution[i]--;
                    current_invariants.insert(current_invariants.end(), current_i_invariants.begin(), current_i_invariants.end());
                }
            }
            solution_invariants = current_invariants;
        }
        invariants_with_data.insert(invariants_with_data.end(), solution_invariants.begin(), solution_invariants.end());
    }

    t_invariants invariants = {};
    std::ranges::transform(invariants_with_data, std::back_inserter(invariants),
                           [](t_inv_data x) { return std::get<0>(x); });

    return invariants;
}