#include "representation/PetriNet.hpp"

bool PetriNet::check_node(const std::string& node) const {
    if (!places.contains(node)) {
        std::cerr << "Place with name \'" << node << "\' already exists." << std::endl;
        return false;
    }
    else if (!transitions.contains(node)) {
        std::cerr << "Transition with name \'" << node << "\' already exists." << std::endl;
        return false;
    }
    return true;
}

PetriNet& PetriNet::add_place(const place_t& place) {
    if (check_node(place)) {
        places.insert(place);
    }
    return *this;
}

PetriNet& PetriNet::add_transition(const transition_t& transition) {
    if (check_node(transition)) {
        transitions.insert(transition);
    }
    return *this;
}

PetriNet& PetriNet::add_edge(const place_t& place, const transition_t& transition, weigh_t weight) {
    if (places.contains(place)) {
        if (places.contains(transition)) {
            std::cerr << "Can't add edge between two places.";
            return *this;
        }
    }
    else {
        places.insert(place);
    }
    if (transitions.contains(transition)) {
        if (transitions.contains(place)) {
            std::cerr << "Can't add edge between two transitions.";
            return *this;
        }
    }
    else {
        transitions.insert(transition);
    }
    edges.insert({{place, transition}, weight});
    return *this;
}

LabeledPetriNet& LabeledPetriNet::set_initial_marking(const place_t& place, weigh_t weight) {
    if (check_node(place)) {
        marking.insert({place, weight});
    }
    return *this;
}

bool LabeledPetriNet::is_enabled(const transition_t& transition) {
    if (!transitions.contains(transition)) {
        std::cerr << "Transition with name \'" << transition << "\' does not exist in net." << std::endl;
    }
    for (const auto& [place, place_marking]: marking) {
        if (place_marking < edges[{place, transition}]) {
            return false;
        }
    }
    return true;
}

LabeledPetriNet& LabeledPetriNet::fire(const transition_t& transition) {
    if (is_enabled(transition)) {
        for (auto& [place, place_marking]: marking) {
            place_marking -= edges[{place, transition}];
        }
    }
    return *this;
}

PetriNetMVP::PetriNetMVP(const places_t& places, const transitions_t& transitions) {
    for (const auto& place: places) {
        this->places.insert({place, this->places.size()});
    }
    for (const auto& transition: transitions) {
        this->transitions.insert({transition, this->transitions.size()});
    }
    input_weight_matrix.reserve(places.size() * transitions.size());
    fundamental_weight_matrix.reserve(places.size() * transitions.size());
}

place_id_t PetriNetMVP::get_place_id(const place_t& place) const {
    return places.at(place);
}

transition_id_t PetriNetMVP::get_transition_id(const transition_t& transition) const {
    return transitions.at(transition);
}

prefix_t PetriNetMVP::get_prefix(place_id_t index) const {
    return {input_weight_matrix.begin() + index * places.size(), input_weight_matrix.begin() + (index + 1u) * places.size()};
}

residual_t PetriNetMVP::get_residual(transition_id_t index) const {
    return {output_weight_matrix.begin() + index * places.size(), output_weight_matrix.begin() + (index + 1u) * places.size()};
}

SLDEProblem PetriNetMVP::to_problem() const {
    return SLDEProblem::CreateProblem(fundamental_weight_matrix, places.size(), transitions.size());
}

PetriNetMVP &PetriNet::to_mvp() {
    PetriNetMVP net(places, transitions);
    for (const auto& transition: transitions) {
        size_t i = net.transitions[transition];
        for (const auto& place: places) {
            size_t j = net.places[place];
            auto index = i * places.size() + j;
            net.input_weight_matrix[index] = edges.contains({place, transition})? edges[{place, transition}]: 0u;
            net.output_weight_matrix[index] = edges.contains({transition, place})? edges[{transition, place}]: 0u;
            net.fundamental_weight_matrix[index] = static_cast<__int32>(net.output_weight_matrix[index]) - static_cast<__int32>(net.input_weight_matrix[index]);
        }
    }
    return net;
}

LabeledPetriNet::LabeledPetriNet(PetriNet&& net):
    PetriNet(std::move(net))
{}

LabeledPetriNetMVP::LabeledPetriNetMVP(PetriNetMVP&& net):
    PetriNetMVP(std::move(net))
{}

const std::vector<tokens>& LabeledPetriNetMVP::get_marking() const {
    return marking;
}

LabeledPetriNetMVP &LabeledPetriNet::to_mvp() {
    LabeledPetriNetMVP net(std::move(static_cast<PetriNet&>(*this).to_mvp()));
    net.marking.reserve(marking.size());
    for (const auto& [place, tokens]: marking) {
        net.marking[net.places[place]] = tokens;
    }
    return net;
}