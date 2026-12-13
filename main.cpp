#include <iostream>
#include "dense/dense_matrix.hpp"
#include "sparse/csr_matrix.hpp"
#include "cg.hpp"


void print_result(CGResult result)
{
    if(result.status == CGStatus::Success)
    {
        std::cout << "Solver converge success with " << result.iterations 
        << " iterations, residue norm: " << result.residual_norm << std::endl;
    } else if (result.status == CGStatus::MaxIterations)
    {
        std::cout << "Solver reach max_iterations " << result.iterations 
        << ", residue norm: " << result.residual_norm << std::endl;
    }else
    {
        std::cout << "Solver failed at iteration " << result.iterations
         << ", residue norm: " << result.residual_norm << std::endl;
    }
}

int main()
{
    // 1. construct or import the linear system, i.e. SPD matrix A, vector b, and a binary signal CSR. 

    // 2. Initial guess x0

    // 3. call cg(...)

    // 4. print solution

    // 5. check residue, and also error if we know the true solution. 

    int n = 2;

    std::cout << "------------------------------------Testing dense----------------------------------------------" << std::endl;
    double data[] = {
        4.0, 1.0, 
        1.0, 3.0
    };

    DenseMatrix A(data, n);
    double x[] = {
        0.0, 
        0.0
    };

    double b[] = {
        1.0, 
        2.0
    };

    CGResult dense_result = cg(A, b, x, 1e-12, 1e-12, 100);

    print_result(dense_result);

    std::cout << "x = [" << x[0] << ", " << x[1] << "]" << std::endl;


    std::cout << "------------------------------------Testing sparse----------------------------------------------" << std::endl;
    double values[] = {4.0, 1.0, 1.0, 3.0};
    int col_idx[] = {0, 1, 0, 1};
    int row_offsets[] = {0, 2, 4};
    CSRMatrix CSR_A(values, col_idx, row_offsets, n);
    double x_csr[] = {
        0.0, 
        0.0
    };
    CGResult sparse_result = cg(CSR_A, b, x_csr, 1e-12, 1e-12, 100);
    print_result(sparse_result);
    std::cout << "x = [" << x_csr[0] << ", " << x_csr[1] << "]" << std::endl;

    

    

    return 0;


}