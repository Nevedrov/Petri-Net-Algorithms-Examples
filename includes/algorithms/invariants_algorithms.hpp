#ifndef PETRINETTOOLS_PETRINETSALGORITHMS_HPP
#define PETRINETTOOLS_PETRINETSALGORITHMS_HPP

#include "representation/PetriNet.hpp"
#include "LDSE-solver/TSSBuilder.hpp"

using t_inv_data = std::tuple<t_i_sequence, prefix_t, residual_t>;

using t_inv_data_vec = std::vector<std::tuple<t_i_sequence, prefix_t, residual_t>>;

t_invariants find_t_invariants_sequences(const LabeledPetriNetMVP& net, const basis_vectors_t& solutions);

#endif //PETRINETTOOLS_PETRINETSALGORITHMS_HPP
