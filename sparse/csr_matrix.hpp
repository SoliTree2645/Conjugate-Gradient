#pragma once 
#include "linear_operator.hpp"
#include "read_mtx.hpp"
#include <vector>
#include <cstddef>


class CSRMatrix : public LinearOperator
{
public:
    explicit CSRMatrix(const MTXMatrix& matrix);
        

    int size() const override;

    std::size_t nnz() const; 

    void apply(const double* x, double* y) const override;

private:
    void build_from_mtx(const MTXMatrix& matrix);
    std::vector<double> values_;
    std::vector<int> col_idx_;
    std::vector<int> row_offsets_;
    int n_;
};