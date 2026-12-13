#pragma once
#include "linear_operator.hpp"

class DenseMatrix : public LinearOperator
{
public: 
    DenseMatrix(const double* data, int n)
        : data_(data), n_(n)
    {}

    int size() const override;

    void apply(const double* x, double* y) const override;

private:
    const double* data_;
    int n_;
    
};