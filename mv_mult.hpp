#pragma once




void matvec(const double* A, // read-only n*n contiguous doubles
            const double* x,  // read-only n doubles
            double* y, // output, n doubles  
            int n);