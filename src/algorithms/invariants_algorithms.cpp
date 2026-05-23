#include "algorithms/invariants_algorithms.hpp"

#include <algorithm>

std::pair<basis_vector_t, basis_vectors_t> solve_non_homogenous_LDSE(SLDEProblem& problem, const std::vector<int>& b) {
    basis_vectors_t solution_basis;
    basis_vector_t partial_solution;

    partial_solution.reserve(b.size());
    for (size_t i = 0; i < b.size(); ++i) {
        partial_solution.push_back(0);
    }

    problem.to_nonhomogenous(b);
    auto solutions = TSSBuilder::Solve(problem);

    bool is_found_partial_solution = false;
    for (auto solution : solutions) {
        if (solution.back() == 0) {
            basis_vector_t new_solution(solution.begin(), solution.end()-1);
            solution_basis.push_back(solution);
        }
        else if (solution.back() == 1 && !is_found_partial_solution) {
            partial_solution = basis_vector_t(solution.begin(), solution.end() - 1);
            is_found_partial_solution = true;
        }
    }
    return {partial_solution, solution_basis};
}

bool is_zero_vec(std::vector<int>& vec) {
    return std::ranges::all_of(vec.begin(), vec.end(), [](int i) { return i != 0; });
}

t_invariants find_t_invariants_sequences(PetriNetMVP& net) {
    t_invariants invariants;
    auto problem = net.to_problem();
    basis_vectors_t solutions =  TSSBuilder::Solve(problem);
    for (auto solution : solutions) {
        t_invariants solution_invariants = {};
        if (is_zero_vec(solution)) {
            break;
        }

        for (size_t i = 0u; i < solutions.size(); ++i) {
            if (solution[i] != 0) {
                solution_invariants.push_back(t_i_sequence{i});
            }
        }

        while (!is_zero_vec(solution)) {
            t_invariants current_invariants = {};
            for (size_t i = 0u; i < solutions.size(); ++i) {
                t_invariants current_i_invariants = {};
                if (solution[i] != 0) {
                    for (auto& invariant : solution_invariants) {
                        auto new_invariant = invariant;
                        new_invariant.push_back(i);
                        current_i_invariants.push_back(invariant);
                    }
                    solution[i]--;
                    current_invariants.insert(current_invariants.end(), current_i_invariants.begin(), current_i_invariants.end());
                }
            }
            solution_invariants = current_invariants;
        }
        invariants.insert(invariants.end(), solution_invariants.begin(), solution_invariants.end());
    }

    return invariants;
}