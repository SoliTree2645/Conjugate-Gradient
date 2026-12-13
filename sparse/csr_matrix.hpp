#pragma once 
#include "linear_operator.hpp"


class CSRMatrix : public LinearOperator
{
public:
    CSRMatrix(const double* values, const int* col_idx, const int* row_offsets, int n)
        : values_(values), col_idx_(col_idx), row_offsets_(row_offsets), n_(n)
    {}

    int size() const override;

    void apply(const double* x, double* y) const override;

private:
    const double* values_;
    const int* col_idx_;
    const int* row_offsets_;
    int n_;
};