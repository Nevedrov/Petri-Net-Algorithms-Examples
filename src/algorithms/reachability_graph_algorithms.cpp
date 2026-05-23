#include "algorithms/reachability_graph_algorithms.hpp"

#include "LDSE-solver//utility.hpp"
#include "algorithms/utility.hpp"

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

void fill_t_invariants_reachability_graph(ReachabilityGraph& graph, const LabeledPetriNetMVP& net, const basis_vectors_t& solutions) {
    const std::vector<t_i_sequence> t_invariants_sequences = find_t_invariants_sequences(net, solutions);

    if (t_invariants_sequences.empty()) {
        return;
    }

    const auto& initial_marking = net.get_marking();
    graph.marking_nodes.insert(initial_marking);

    for (const auto& transition_sequence : t_invariants_sequences) {
        auto current_marking = initial_marking;
        for (auto transition_id: transition_sequence) {
            auto next_marking = current_marking;
            vec_add(next_marking, net.get_delta(transition_id));
            graph.marking_nodes.insert(next_marking);
            graph.edges.emplace(current_marking, transition_id, next_marking);
        }
    }
}

ReachabilityGraph make_partial_reachability_graph(const LabeledPetriNetMVP& net, const marking_vec_t& final) {
    const auto delta = vec_sub(net.get_marking(), final);
    auto problem = net.to_problem();
    auto [partial_solution, solution_basis] = solve_non_homogenous_LDSE(problem, delta);
    ReachabilityGraph graph;
    fill_t_invariants_reachability_graph(graph, net, basis_vectors_t{partial_solution});
    return graph;
}

ReachabilityGraph make_t_invariants_reachability_graph(const LabeledPetriNetMVP& net, const marking_vec_t& final) {
    const auto delta = vec_sub(net.get_marking(), final);
    auto problem = net.to_problem();
    auto [partial_solution, solution_basis] = solve_non_homogenous_LDSE(problem, delta);
    ReachabilityGraph graph;
    fill_t_invariants_reachability_graph(graph, net, solution_basis);
    return graph;
}

ReachabilityGraph make_full_reachability_graph(const LabeledPetriNetMVP& net, const marking_vec_t& final) {
    const auto delta = vec_sub(net.get_marking(), final);
    auto problem = net.to_problem();
    auto [partial_solution, solution_basis] = solve_non_homogenous_LDSE(problem, delta);
    ReachabilityGraph graph;
    fill_t_invariants_reachability_graph(graph, net, solution_basis);
    fill_t_invariants_reachability_graph(graph, net, basis_vectors_t{partial_solution});
    return graph;
}