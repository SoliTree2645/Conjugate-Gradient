#pragma once
#include "linear_operator.hpp"

enum class CGStatus
{
    Success, 
    MaxIterations, 
    Breakdown
};

struct CGResult 
{
    CGStatus status; 
    int iterations;
    double residual_norm;
};


CGResult cg(const LinearOperator& A,  
    const double* b, 
    double* x, 
    double atol, 
    double rtol, 
    int max_itr
);