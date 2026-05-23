#include "representation/PetriNet.hpp"

#include <vector>
#include <algorithm>
#include <fstream>
#include <ranges>
#include <sstream>

PetriNet& PetriNet::add_place(const place_t& place) {
    places.insert(place);
    return *this;
}

PetriNet& PetriNet::add_transition(const transition_t& transition) {
    transitions.insert(transition);
    return *this;
}


PetriNet& PetriNet::add_place_to_transition_edge(const place_t& place, const transition_t& transition, weigh_t weight) {
    add_place(place);
    add_transition(transition);
    edges.insert({{place, transition}, weight});
    return *this;
}

PetriNet& PetriNet::add_transition_to_place_edge(const transition_t& transition, const place_t& place, weigh_t weight) {
    add_place(place);
    add_transition(transition);
    edges.insert({{transition, place}, weight});
    return *this;
}

LabeledPetriNet& LabeledPetriNet::set_initial_marking(const place_t& place, weigh_t weight) {
    add_place(place);
    marking[place] = weight;
    return *this;
}

bool LabeledPetriNet::is_enabled(const transition_t& transition) {
    if (!transitions.contains(transition)) {
        std::cerr << "Transition with name \'" << transition << "\' does not exist in net." << std::endl;
    }
    for (const auto& [place, place_marking]: marking) {
        auto it = edges.find({place, transition});
        weigh_t required = (it != edges.end()) ? it->second : 0;
        if (place_marking < required) {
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
    input_weight_matrix.resize(places.size() * transitions.size(), 0u);
    output_weight_matrix.resize(places.size() * transitions.size(), 0u);
    fundamental_weight_matrix.resize(places.size() * transitions.size(), 0);
}

t_i_sequence PetriNetMVP::to_indexes_sequence(const t_sequence& sequence) const {
    auto index_sequence = sequence | std::views::transform([&](const transition_t& transition) {
        if (transitions.contains(transition)) {
            return transitions.at(transition);
        }
        else {
            throw std::runtime_error("Net does not have transition '" + transition + "'");
        }
    });
    return {index_sequence.begin(), index_sequence.end()};
}

size_t PetriNetMVP::get_rows() const noexcept {
    return places.size();
}

size_t PetriNetMVP::get_cols() const noexcept {
    return transitions.size();
}

place_id_t PetriNetMVP::get_place_id(const place_t& place) const {
    return places.at(place);
}

transition_id_t PetriNetMVP::get_transition_id(const transition_t& transition) const {
    return transitions.at(transition);
}

prefix_t PetriNetMVP::get_prefix(place_id_t index) const {
    return std::vector<size_t>(input_weight_matrix.begin() + index * places.size(), input_weight_matrix.begin() + (index + 1u) * places.size());

}

residual_t PetriNetMVP::get_residual(transition_id_t index) const {
    return std::vector<size_t>(output_weight_matrix.begin() + index * places.size(), output_weight_matrix.begin() + (index + 1u) * places.size());
}

std::vector<__int32> PetriNetMVP::get_delta(transition_id_t index) const {
    return std::vector<__int32>(fundamental_weight_matrix.begin() + index * places.size(), fundamental_weight_matrix.begin() + (index + 1u) * places.size());
}

SLDEProblem PetriNetMVP::to_problem() const {
    return SLDEProblem::CreateProblem(fundamental_weight_matrix, places.size(), transitions.size());
}

PetriNetMVP PetriNet::to_mvp() {
    PetriNetMVP net(places, transitions);
    for (const auto& transition: transitions) {
        size_t i = net.transitions[transition];
        for (const auto& place: places) {
            size_t j = net.places.at(place);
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

const marking_vec_t& LabeledPetriNetMVP::get_marking() const {
    return marking;
}

LabeledPetriNetMVP LabeledPetriNet::to_mvp() {
    LabeledPetriNetMVP net(std::move(static_cast<PetriNet&>(*this).to_mvp()));
    net.marking.resize(places.size(), 0);
    for (const auto& [place, tokens]: marking) {
        net.marking[net.places[place]] = tokens;
    }
    return net;
}

LabeledPetriNet LabeledPetriNet::read(std::string_view& file_name) {
    LabeledPetriNet net;
    std::ifstream file{std::string(file_name)};

    if (!file.is_open()) {
        throw std::runtime_error("Cannot open file: " + std::string(file_name));
    }

    std::string line;
    size_t line_number = 0;

    while (std::getline(file, line)) {
        line_number++;

        if (line.empty() || line.front() == '#') {                      //# symbol show start of comment
            continue;
        }

        std::istringstream iss(line);
        std::string command;
        iss >> command;

        if (command == "P") {                                           //P symbol show start of place definition
            std::string place_name;
            if (!(iss >> place_name)) {
                throw std::invalid_argument("Line " + std::to_string(line_number) + ": P command requires a place name.");
            }
            net.add_place(place_name);

            __int32 tokens;
            if (iss >> tokens) {
                if (tokens < 0) {
                    throw std::invalid_argument("Line " + std::to_string(line_number) +
                            ": Invalid token number for place. Must be a non-negative integer number.");
                }
                net.set_initial_marking(place_name, tokens);
            } else if (!iss.eof()) {
                throw std::invalid_argument("Line " + std::to_string(line_number) + ": Must be a non-negative integer number.");
            }
        }
        else if (command == "T") {                                      //T symbol show start of transition definition
            std::string transition_name;
            if (!(iss >> transition_name)) {
                throw std::invalid_argument("Line " + std::to_string(line_number) + ": T command requires transition name.");
            }
            net.add_transition(transition_name);
        }
        else if (command == "I" || command == "O") {
            std::string from_node, to_node;
            weigh_t weight;

            if (!(iss >> from_node >> to_node >> weight)) {
                throw std::invalid_argument("Line " + std::to_string(line_number) +
                                            ": " + command + " command incorrect format. Use correct format:"
                                                             " <from> <to> <weight (number)>.");
            }

            if (command == "I") {
                net.add_place_to_transition_edge(from_node, to_node, weight);
            } else {
                net.add_transition_to_place_edge(from_node, to_node, weight); // from_node - це перехід у цьому випадку
            }
        }
        else {
            throw std::invalid_argument("Line " + std::to_string(line_number) +
                                        ": Unknown command '" + command + "'.");
        }
    }

    return net;
}