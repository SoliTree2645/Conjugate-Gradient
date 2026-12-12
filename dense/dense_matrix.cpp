#include "dense/dense_matrix.hpp"
#include "dense/dense_matvec.hpp"

int DenseMatrix::size() const 
{
    return n_;
}

void DenseMatrix::apply(const double* x, double* y) const
{
    dense_matvec(data_, x, y, n_);
}