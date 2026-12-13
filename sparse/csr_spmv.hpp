#pragma once

void csr_spmv(const double* values, const int* col_idx, const int* row_offsets,  
    const double* x, 
    double* y, 
    int n
);