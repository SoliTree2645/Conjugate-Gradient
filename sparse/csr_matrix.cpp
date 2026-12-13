#include "sparse/csr_matrix.hpp"
#include "sparse/csr_spmv.hpp"

int CSRMatrix::size() const
{
    return n_;
}


void CSRMatrix::apply(const double* x, double* y) const
{
    csr_spmv(values_, col_idx_, row_offsets_, x, y, n_);
}