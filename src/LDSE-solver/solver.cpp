#include "LDSE-solver\solver.hpp"

#include <iostream>

std::vector<__int32> SLDEProblem::get_row_data(size_t i) const {
    return {matrix.begin() + i * _cols, matrix.begin() + i * _cols + _cols};
}

__int32& SLDEProblem::get(size_t i, size_t j) {
    __int32& element = matrix[i * _cols + j];
    return element;
}

const __int32& SLDEProblem::get(size_t i, size_t j) const {
    const __int32& element = matrix[i * _cols + j];
    return element;
}

ProblemRow SLDEProblem::operator[](size_t i) {
    ProblemRow row(&matrix, i, _cols);
    return row;
}

const ProblemRow SLDEProblem::operator[](size_t i) const {
    ProblemRow row(const_cast<std::vector<__int32>*>(&matrix), i, _cols);
    return row;
}

SLDEProblem SLDEProblem::CreateProblem(size_t rows, size_t cols) {
    SLDEProblem new_problem;
    new_problem.matrix = std::vector<__int32>(rows*cols, 0);
    new_problem._rows = rows;
    new_problem._cols = cols;
    return new_problem;
}

SLDEProblem SLDEProblem::CreateDiagonalProblem(size_t size) {
    SLDEProblem new_problem = CreateProblem(size, size);
    for (size_t i = 0; i < size; ++i) {
        new_problem[i][i] = 1;
    }
    return new_problem;
}

SLDEProblem SLDEProblem::CreateProblem(std::initializer_list<std::initializer_list<__int32>> data) {
    SLDEProblem problem = CreateProblem(data.size(), data.begin()->size());
    for (const auto& row: data) {
        for (const auto& elem: row) {
            problem.matrix.push_back(elem);
        }
    }
    return problem;
}

SLDEProblem SLDEProblem::CreateProblem(const std::vector<__int32>& data, size_t rows, size_t cols) {
    SLDEProblem problem = CreateProblem(rows, cols);
    problem.matrix = data;
    return problem;
}

SLDEProblem SLDEProblem::CreateProblem(const basis_vectors_t& data) {
    SLDEProblem problem = CreateProblem(data.size(), data.begin()->size());
    size_t pos(0u);
    for (const auto& row: data) {
        for (const auto& elem: row) {
            problem.matrix[pos] = elem;
            pos++;
        }
    }
    return problem;
}

void SLDEProblem::to_nonhomogenous(const std::vector<__int32>& column) {
    SLDEProblem new_problem = CreateProblem(_rows, _cols + 1u);
    for (size_t i = 0; i < new_problem.rows(); ++i) {
        for (size_t j = 0; j < new_problem.cols(); ++j) {
            new_problem.matrix[i * new_problem.cols() + j] = matrix[i * new_problem.cols() + j];
        }
    }
    for (size_t i = 0; i < new_problem.rows(); ++i) {
        new_problem.matrix[i] = -column[i];
    }
    std::swap(*this, new_problem);
}

void SLDEProblem::transpose() {
    std::vector<__int32> transposed_matrix(_rows * _cols);
    for (size_t j = 0; j < _cols; ++j) {
        for (size_t i = 0; i < _rows; ++i) {
            transposed_matrix.push_back(get(i, j));
        }
    };
    std::swap(matrix, transposed_matrix);
    std::swap(_rows, _cols);
}

__int32 SLDEProblem::scalar_product(const std::vector<__int32>& a, const std::vector<__int32>& b) {
    __int32 sum = 0;
    for (size_t i = 0; i < a.size(); ++i) {
        sum += a[i] * b[i];
    }
    return sum;
}

__int32 SLDEProblem::calculate_equation_func(size_t i, const std::vector<__int32>& basis_vector, SLDEProblem& problem) {
    __int32 sum = 0;
    ProblemRow row = problem[i];
    for (size_t j = 0; j < problem.cols(); ++j) {
        sum += row[j] * basis_vector[j];
    }
    return sum;
}

size_t SLDEProblem::rows() const {
    return _rows;
}

size_t SLDEProblem::cols() const {
    return _cols;
}
