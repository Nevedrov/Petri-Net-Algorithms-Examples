#include "LDSE-solver\solver.hpp"
#include "LDSE-solver\utility.hpp"
#include "LDSE-solver\TSSBuilder.hpp"

#include <iostream>
#include <limits>

basis_vectors_t get_basis_vectors(size_t n) {
    basis_vectors_t basis(n);
    for (size_t i = 0u; i < n; ++i) {
        auto basis_vector = std::vector<__int32>(n, 0);
        basis_vector[i] = 1;
        basis[i] = basis_vector;
    }
    return basis;
}

void split_basis_vectors(size_t row, SLDEProblem& problem, basis_vectors_t& basis, basis_vectors_t& m_zero,
    basis_vectors_t& m_minus, basis_vectors_t& m_plus) {
    for (auto& basis_vector : basis) {
        __int32 scalar_product = SLDEProblem::calculate_equation_func(row,basis_vector,problem);
        if (scalar_product == 0) {
            m_zero.push_back(basis_vector);
        }
        else if (scalar_product < 0) {
            m_minus.push_back(basis_vector);
        }
        else {
            m_plus.push_back(basis_vector);
        }
    }
}

void calculate_next_basis(size_t row, SLDEProblem& problem, basis_vectors_t& basis, basis_vectors_t& m_zero,
  basis_vectors_t& m_minus, basis_vectors_t& m_plus) {
    basis.clear();

    for (const auto& basis_vector : m_zero) {
        basis.push_back(basis_vector);
    }

    for (const auto& orig_neg_vector : m_minus) {
        for (const auto& orig_pos_vector : m_plus) {
            auto neg = -SLDEProblem::calculate_equation_func(row, orig_neg_vector, problem);
            auto pos = SLDEProblem::calculate_equation_func(row, orig_pos_vector, problem);

            auto pos_vector = orig_pos_vector;
            auto neg_vector = orig_neg_vector;

            multiply(pos_vector, neg);
            multiply(neg_vector, pos);

            basis.push_back(sum(neg_vector, pos_vector));
        }
    }

    m_zero.clear();
    m_minus.clear();
    m_plus.clear();
}

void clear(basis_vectors_t& basis, size_t cols) {
    if (basis.empty()) return;

    __int32 max_elem = std::numeric_limits<__int32>::min();
    for (const auto& basis_vector: basis) {
        for (const auto& elem : basis_vector) {
            if (elem > max_elem) {
                max_elem = elem;
            }
        }
    }

    for (auto it = basis.begin(); it != basis.end(); ) {
        bool is_redundant = false;

        for (auto jt = it + 1; jt != basis.end(); ++jt) {
            bool clear_flag = true;
            for (size_t k = 0u; k < cols; ++k) {
                if ((*jt)[k] >= max_elem * (*it)[k]) {
                    clear_flag = false;
                    break;
                }
            }

            if (clear_flag) {
                is_redundant = true;
                break;
            }
        }

        if (is_redundant) {
            it = basis.erase(it);
        } else {
            ++it;
        }
    }
}


basis_vectors_t TSSBuilder::Solve(SLDEProblem& problem) {
    auto rows = problem.rows();
    auto cols = problem.cols();
    auto basis = get_basis_vectors(cols);
    std::vector<std::vector<__int32>> m_zero;
    std::vector<std::vector<__int32>> m_minus;
    std::vector<std::vector<__int32>> m_plus;
    m_zero.reserve(cols * rows);
    m_minus.reserve(cols * rows);
    m_plus.reserve(cols * rows);

    for (size_t i = 0; i < rows; i++) {
        split_basis_vectors(i, problem, basis, m_zero, m_minus, m_plus);
        calculate_next_basis(i, problem, basis, m_zero, m_minus, m_plus);
    }
    clear(basis, cols);
    return basis;
}