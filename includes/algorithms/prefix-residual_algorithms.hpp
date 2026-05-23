#ifndef PETRINETTOOLS_PREFIX_RESIDUAL_ALGORITHMS_HPP
#define PETRINETTOOLS_PREFIX_RESIDUAL_ALGORITHMS_HPP

#include "representation/PetriNet.hpp"

std::pair<prefix_t, residual_t> find_prefix_and_residual(const PetriNetMVP& net, const t_i_sequence& sequence);

bool is_reachable(const LabeledPetriNetMVP& net, const t_i_sequence& sequence);

bool is_repeatable(const LabeledPetriNetMVP& net, const t_i_sequence& sequence);

bool is_stationary_repeatable(const LabeledPetriNetMVP& net, const t_i_sequence& sequence);

#endif //PETRINETTOOLS_PREFIX_RESIDUAL_ALGORITHMS_HPP
