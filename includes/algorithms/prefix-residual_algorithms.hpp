#ifndef PETRINETTOOLS_PREFIX_RESIDUAL_ALGORITHMS_HPP
#define PETRINETTOOLS_PREFIX_RESIDUAL_ALGORITHMS_HPP

#include "representation/PetriNet.hpp"
#include "representation/RegexpAST.hpp"

std::pair<prefix_t, residual_t> find_prefix_and_residual(const PetriNetMVP& net, const t_i_sequence& sequence);

std::pair<prefix_t, residual_t> parallel_find_prefix_and_residual(const PetriNetMVP& net, const t_i_sequence& sequence, size_t workers = 0);

std::pair<prefix_t, residual_t> find_regexp_prefix_and_residual(const PetriNetMVP& net, const ASTNode_t& root);

bool is_reachable(const LabeledPetriNetMVP& net, const t_i_sequence& sequence, size_t workers = 0);

bool is_repeatable(const LabeledPetriNetMVP& net, const t_i_sequence& sequence, size_t workers = 0);

bool is_stationary_repeatable(const LabeledPetriNetMVP& net, const t_i_sequence& sequence, size_t workers = 0);

bool is_reachable(const LabeledPetriNetMVP& net, const ASTNode_t& root);

bool is_repeatable(const LabeledPetriNetMVP& net, const ASTNode_t& root);

bool is_stationary_repeatable(const LabeledPetriNetMVP& net, const ASTNode_t& root);

#endif //PETRINETTOOLS_PREFIX_RESIDUAL_ALGORITHMS_HPP