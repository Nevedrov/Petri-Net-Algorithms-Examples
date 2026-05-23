#include <algorithm>
#include <future>

#include "algorithms/utility.hpp"
#include "algorithms/prefix-residual_algorithms.hpp"

std::pair<prefix_t, residual_t> find_prefix_and_residual(const PetriNetMVP& net, const t_i_sequence& sequence) {
    size_t i(0u);
    prefix_t prefix = net.get_prefix(sequence[i]);
    residual_t residual = net.get_residual(sequence[i++]);
    for (; i < sequence.size(); ++i) {
        vec_add(prefix, positive_vec_diff(net.get_prefix(sequence[i]), residual));
        auto transition_residual = net.get_residual(sequence[i]);
        vec_add(transition_residual, positive_vec_diff(residual, net.get_prefix(sequence[i])));
        residual = std::move(transition_residual);
    }

    return {prefix, residual};
}

template <typename T>
std::vector<std::vector<T>> split_vector(const std::vector<T>& data, size_t num_chunks) {
    std::vector<std::vector<T>> chunks;
    size_t total_size = data.size();
    size_t chunk_size = total_size / num_chunks;
    size_t remainder = total_size % num_chunks;

    auto start_it = data.begin();
    for (size_t i = 0; i < num_chunks; ++i) {
        size_t current_chunk_size = chunk_size + (i < remainder ? 1 : 0);
        auto end_it = start_it + current_chunk_size;

        chunks.emplace_back(start_it, end_it);

        start_it = end_it;
    }
    return chunks;
}

std::pair<prefix_t, residual_t> parallel_find_prefix_and_residual(const PetriNetMVP& net, const t_i_sequence& sequence, size_t workers) {
    if (workers == 0) {
        return find_prefix_and_residual(net, sequence);
    }

    if (workers > sequence.size()) {
        workers = sequence.size();
    }

    std::vector<prefix_t> prefixes(workers);
    std::vector<residual_t> residuals(workers);
    std::vector<std::future<std::pair<prefix_t, residual_t>>> futures(workers);

    auto vector_chunks = split_vector(sequence, workers);

    for (auto & vector_chunk : vector_chunks) {
        futures.push_back(std::async(std::launch::async, find_prefix_and_residual, net, vector_chunk));
    }

    prefix_t sequence_prefix(net.get_rows(), 0);
    std::vector<__int32> d(net.get_rows(), 0);

    for (auto & future : futures) {
        auto [prefix, residual] = future.get();
        auto next_sequence_prefix = sequence_prefix;
        vec_add(d, positive_vec_diff(prefix, sequence_prefix));
        prefix = vec_add(next_sequence_prefix, d);
        sequence_prefix = vec_max(sequence_prefix, next_sequence_prefix);
    }

    residual_t sequence_residual = vec_add(sequence_prefix, d);

    return {sequence_prefix, sequence_residual};
}

std::pair<prefix_t, residual_t> regexp_concatenation(const PetriNetMVP& net, const ASTNode_vec& nodes) {
    prefix_t sequence_prefix = prefix_t(net.get_rows(),0);
    std::vector<__int32> d;

    for (const auto& node: nodes) {
        if (node != nullptr) {
            auto [prefix, residual] = find_regexp_prefix_and_residual(net, node);
            auto next_sequence_prefix = sequence_prefix;
            vec_add(d, positive_vec_diff(prefix, sequence_prefix));
            prefix = vec_add(next_sequence_prefix, d);
            sequence_prefix = vec_max(sequence_prefix, next_sequence_prefix);
        }
    }

    residual_t sequence_residual = vec_add(sequence_prefix, d);

    return {sequence_prefix, sequence_residual};
}

std::pair<prefix_t, residual_t> regexp_disjunction(const PetriNetMVP& net, const ASTNode_vec& nodes) {
    prefix_t sequence_prefix = prefix_t(net.get_rows(),0);
    residual_t sequence_residual = residual_t(net.get_rows(),0);

    for (const auto& node: nodes) {
        auto [prefix, residual] = find_regexp_prefix_and_residual(net, node);
        sequence_prefix = vec_max(sequence_prefix, prefix);
        sequence_residual = vec_min(sequence_prefix, prefix);
    }

    return {sequence_prefix, sequence_residual};
}

std::pair<prefix_t, residual_t> regexp_iteration(const PetriNetMVP& net, const ASTNode_t& node) {
    auto [prefix, residual]  = find_regexp_prefix_and_residual(net, node->child);

    for (size_t i = 0; i < net.get_rows(); ++i) {
        if (prefix[i] < residual[i]) {
            residual[i] = 0;
        }
        else if (prefix[i] > residual[i]) {
            prefix[i] = std::numeric_limits<tokens_t>::max();
            residual[i] = std::numeric_limits<tokens_t>::max();
        }
    }

    return {prefix, residual};
}

std::pair<prefix_t, residual_t> find_regexp_prefix_and_residual(const PetriNetMVP& net, const ASTNode_t& root) {
    prefix_t prefix;
    residual_t residual;
    if (root->type == NodeType::string) {
        prefix = net.get_prefix(net.get_place_id(root->string_value));
        residual = net.get_residual(net.get_transition_id(root->string_value));
    }
    else if (root->type == NodeType::conjunction) {
        auto pair = regexp_concatenation(net, root->childs);
        prefix = pair.first;
        residual = pair.second;
    }
    else if (root->type == NodeType::disjunction) {
        auto pair = regexp_disjunction(net, root->childs);
        prefix = pair.first;
        residual = pair.second;
    }
    else {
        auto pair = regexp_iteration(net, root);
        prefix = pair.first;
        residual = pair.second;
    }

    return {prefix, residual};
}

bool is_reachable(const LabeledPetriNetMVP &net, const t_i_sequence &sequence, size_t workers) {
    const auto [prefix, residual] = parallel_find_prefix_and_residual(net, sequence, workers);
    return vec_contains(net.get_marking(), prefix);
}

bool is_repeatable(const LabeledPetriNetMVP &net, const t_i_sequence &sequence, size_t workers) {
    const auto [prefix, residual] = parallel_find_prefix_and_residual(net, sequence, workers);
    return vec_contains(net.get_marking(), prefix) && vec_contains(residual, prefix);
}

bool is_stationary_repeatable(const LabeledPetriNetMVP &net, const t_i_sequence &sequence, size_t workers) {
    const auto [prefix, residual] = parallel_find_prefix_and_residual(net, sequence, workers);
    return vec_contains(net.get_marking(), prefix) && vec_equality(residual, prefix);
}

bool is_reachable(const LabeledPetriNetMVP& net, const ASTNode_t& root) {
    const auto [prefix, residual] = find_regexp_prefix_and_residual(net, root);
    return vec_contains(net.get_marking(), prefix);
}

bool is_repeatable(const LabeledPetriNetMVP& net, const ASTNode_t& root) {
    const auto [prefix, residual] = find_regexp_prefix_and_residual(net, root);
    return vec_contains(net.get_marking(), prefix) && vec_contains(residual, prefix);
}

bool is_stationary_repeatable(const LabeledPetriNetMVP& net, const ASTNode_t& root) {
    const auto [prefix, residual] = find_regexp_prefix_and_residual(net, root);
    return vec_contains(net.get_marking(), prefix) && vec_equality(residual, prefix);
}