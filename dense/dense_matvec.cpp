#include "dense/dense_matrix.hpp"

void dense_matvec(const double* A, const double* x, double* y, int n)
{
    for (int i = 0; i < n; i++)
    {
        y[i] = 0.0;
        for (int j = 0; j < n; j++)
        {
            y[i] += A[i * n + j] * x[j];
        }
    }
}