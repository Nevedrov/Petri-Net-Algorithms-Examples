#ifndef PETRINETTOOLS_REACHABILITYGRAPH_HPP
#define PETRINETTOOLS_REACHABILITYGRAPH_HPP

#include "PetriNet.hpp"

namespace std {
    template<>
    struct hash<marking_vec_t> {
        size_t operator()(const marking_vec_t& v) const noexcept {
            size_t seed = 0;
            for (auto i: v) {
                seed ^= std::hash<decltype(i)>{}(i) + 0x9e3779b9 + (seed << 6) + (seed >> 2);
            }
            return seed;
        }
    };
}

struct tuple_hash {
    template <class T1, class T2, class T3>
    std::size_t operator () (const std::tuple<T1, T2, T3> &p) const {
        auto h1 = std::hash<T1>{}(std::get<0>(p));
        auto h2 = std::hash<T2>{}(std::get<1>(p));
        auto h3 = std::hash<T3>{}(std::get<2>(p));
        return h1 ^ ((h2 ^ (h3 << 1)) << 1);
    }
};

using reachability_graph_edge_t = std::tuple<marking_vec_t, transition_id_t, marking_vec_t>;
using reachability_graph_edges_t = std::unordered_set<reachability_graph_edge_t, tuple_hash>;

struct ReachabilityGraph {
    std::unordered_set<marking_vec_t> marking_nodes = {};
    reachability_graph_edges_t edges = {};
};

#endif //PETRINETTOOLS_REACHABILITYGRAPH_HPP
