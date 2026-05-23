#ifndef PETRINETTOOLS_REACHABILITY_GRAPH_ALGORITHMS_HPP
#define PETRINETTOOLS_REACHABILITY_GRAPH_ALGORITHMS_HPP

#include "representation/ReachabilityGraph.hpp"
#include "invariants_algorithms.hpp"
#include "LDSE-solver/TSSBuilder.hpp"

void fill_partial_reachability_graph(ReachabilityGraph& graph, const LabeledPetriNetMVP& net, const basis_vector_t& partial_solution);

void fill_t_invariants_reachability_graph(ReachabilityGraph& graph, const LabeledPetriNetMVP& net, const basis_vectors_t& solutions);

ReachabilityGraph make_partial_reachability_graph(const LabeledPetriNetMVP& net, const marking_vec_t& final);

ReachabilityGraph make_t_invariants_reachability_graph(const LabeledPetriNetMVP& net);

ReachabilityGraph make_full_reachability_graph(const LabeledPetriNetMVP& net, const marking_vec_t& final);

#endif //PETRINETTOOLS_REACHABILITY_GRAPH_ALGORITHMS_HPP
