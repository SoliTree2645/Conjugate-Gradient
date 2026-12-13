#include "sparse/csr_spmv.hpp"

void csr_spmv(const double* values, const int* col_idx, const int* row_offsets,  
    const double* x, 
    double* y, 
    int n
)
{
    for (int i = 0; i < n; i++)
    {
        y[i] = 0.0;
        
        for (int k = row_offsets[i]; k < row_offsets[i + 1]; k++)
        {
            y[i] += values[k] * x[col_idx[k]];
        }
    }
}