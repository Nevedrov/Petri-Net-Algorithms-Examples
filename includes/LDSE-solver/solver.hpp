#ifndef SOLVER_H
#define SOLVER_H
#include <vector>

using basis_vector_t = std::vector<__int32>;
using basis_vectors_t = std::vector<basis_vector_t>;

class ProblemRow {
    std::vector<__int32>* origin;
    size_t row;
    size_t cols;

    ProblemRow() = default;

public:

    ProblemRow(std::vector<__int32>* origin, size_t row, size_t cols):
    origin(origin),
    row(row),
    cols(cols)
    {}

    const __int32& operator[](size_t i) const {
        return origin->at(row * cols + i);
    }

    __int32& operator[](size_t i) {
        return origin->at(row * cols + i);
    }
};

class SLDEProblem {
    std::vector<__int32> matrix;
    size_t _rows = 0;
    size_t _cols = 0;

    SLDEProblem() = default;

public:

    static __int32 scalar_product(const std::vector<__int32>& a, const std::vector<__int32>& b);

    static SLDEProblem CreateProblem(size_t rows, size_t cols);

    static SLDEProblem CreateDiagonalProblem(size_t size);

    static SLDEProblem CreateProblem(std::initializer_list<std::initializer_list<__int32>> data);

    static SLDEProblem CreateProblem(const std::vector<__int32>& data, size_t rows, size_t cols);

    static SLDEProblem CreateProblem(const basis_vectors_t& data);

    void to_nonhomogenous(const std::vector<__int32>& column);

    void transpose();

    static __int32 calculate_equation_func(size_t row,
        const std::vector<__int32>& basis_vector, SLDEProblem& problem);

    const ProblemRow operator[](size_t row) const;

    ProblemRow operator[](size_t row);

    std::vector<__int32> get_row_data(size_t i) const;

    const __int32& get(size_t i, size_t j) const;

    __int32& get(size_t i, size_t j);

    size_t rows() const;

    size_t cols() const;
};

#endif