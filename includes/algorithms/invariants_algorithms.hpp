#ifndef PETRINETTOOLS_PETRINETSALGORITHMS_HPP
#define PETRINETTOOLS_PETRINETSALGORITHMS_HPP

#include "representation/PetriNet.hpp"
#include "LDSE-solver/TSSBuilder.hpp"

t_invariants find_t_invariants_sequences(PetriNetMVP& net);

#endif //PETRINETTOOLS_PETRINETSALGORITHMS_HPP
