#include <algorithm>
#include <ranges>

#include "algorithms/invariants_algorithms.hpp"

bool check_net_liveness(PetriNetMVP& net) {
    auto problem = net.to_problem();
    auto solutions = TSSBuilder::Solve(problem);
    std::vector<bool> live_transitions(net.get_cols(), false);
    for (const auto& solution : solutions) {
        for (const auto& component: solution) {
            if (component > 0) {
                live_transitions[component] = true;
            }
        }
    }

    return std::ranges::all_of(live_transitions, [](auto component) {return component; });
}

bool check_net_boundness(PetriNetMVP& net) {
    auto problem = net.to_problem();
    problem.transpose();
    auto solutions = TSSBuilder::Solve(problem);
    std::vector<bool> live_transitions(false, net.get_rows());
    for (const auto& solution : solutions) {
        for (const auto& component: solution) {
            if (component > 0) {
                live_transitions[component] = true;
            }
        }
    }

    return std::ranges::all_of(live_transitions, [](auto component) {return component; });
}