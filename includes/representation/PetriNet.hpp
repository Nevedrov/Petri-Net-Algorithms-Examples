#ifndef PETRI_NET_ALGORITHMS_EXAMPLES_PETRINET_HPP
#define PETRI_NET_ALGORITHMS_EXAMPLES_PETRINET_HPP

#include <iostream>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>
#include <string>
#include <span>

#include "LDSE-solver/solver.hpp"


struct pair_hash {
  template <class T1, class T2>
  std::size_t operator () (const std::pair<T1, T2> &p) const {
    auto h1 = std::hash<T1>{}(p.first);
    auto h2 = std::hash<T2>{}(p.second);
    return h1 ^ (h2 << 1);
  }
};

using place_t = std::string;
using transition_t = std::string;

using t_sequence = std::vector<std::string>;
using t_i_sequence = std::vector<size_t>;
using t_invariants = std::vector<t_i_sequence>;

using places_t =  std::unordered_set<place_t>;
using transitions_t =  std::unordered_set<transition_t>;
using weigh_t = size_t;
using edge_t = std::pair<place_t, transition_t>;
using edges_t = std::unordered_map<edge_t, weigh_t, pair_hash>;

using tokens = std::size_t;
using markings_t = std::unordered_map<place_t, tokens>;

using place_id_t = std::size_t;
using transition_id_t = std::size_t;

using places_mvp_t = std::unordered_map<place_t, place_id_t>;
using transitions_mvp_t = std::unordered_map<transition_t, transition_id_t>;

using input_weight_matrix_t = std::vector<weigh_t>;
using output_weight_matrix_t = std::vector<weigh_t>;

using fundamental_weight_matrix_t = std::vector<__int32>;

using marking_vec_t = std::vector<size_t>;

using prefix_t = std::vector<tokens>;
using residual_t = std::vector<tokens>;

class PetriNet;

class LabeledPetriNet;

class PetriNetMVP;

class LabeledPetriNetMVP;

class PetriNet {
protected:
  places_t places = {};
  transitions_t transitions = {};
  edges_t edges = {};

  bool check_node(const std::string& node) const;

public:

  PetriNet() = default;

  PetriNet(const PetriNet& other) = default;

  PetriNet(PetriNet&& other) = default;

  PetriNet& add_place(const place_t& place);

  PetriNet& add_transition(const transition_t& transition);

  PetriNet& add_edge(const place_t& place, const transition_t& transition, weigh_t weight);

  PetriNetMVP& to_mvp();
};

class LabeledPetriNet final : public PetriNet {
  markings_t marking = {};

public:
  LabeledPetriNet() = default;

  LabeledPetriNet(PetriNet&& net);

  LabeledPetriNet& set_initial_marking(const place_t& place, weigh_t weight);

  bool is_enabled(const transition_t& transition);

  LabeledPetriNet& fire(const transition_t& transition);

  LabeledPetriNetMVP& to_mvp();
};

class PetriNetMVP {
  places_mvp_t places = {};
  transitions_mvp_t transitions = {};
  input_weight_matrix_t input_weight_matrix = {};
  output_weight_matrix_t output_weight_matrix = {};
  fundamental_weight_matrix_t fundamental_weight_matrix = {};

public:

  PetriNetMVP(const places_t& places, const transitions_t& transitions);

  place_id_t get_place_id(const place_t& place) const;

  transition_id_t get_transition_id(const transition_t& transition) const;

  prefix_t get_prefix(place_id_t index) const;

  residual_t get_residual(transition_id_t index) const;

  SLDEProblem to_problem() const;

  friend PetriNetMVP& PetriNet::to_mvp();

  friend LabeledPetriNetMVP& LabeledPetriNet::to_mvp();
};

class LabeledPetriNetMVP final : public PetriNetMVP {
  marking_vec_t marking = {};

public:

  LabeledPetriNetMVP(PetriNetMVP&& net);

  const std::vector<tokens>& get_marking() const;

  friend LabeledPetriNetMVP& LabeledPetriNet::to_mvp();
};

#endif //PETRI_NET_ALGORITHMS_EXAMPLES_PETRINET_HPP
