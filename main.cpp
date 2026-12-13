#include <iostream>
#include <string>
#include <vector>
#include <cmath>
#include "dense/dense_matrix.hpp"
#include "sparse/csr_matrix.hpp"
#include "read_mtx.hpp"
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

    

    std::cout << "------------------------------------Testing dense----------------------------------------------" << std::endl;
    double data[] = {
        4.0, 1.0, 
        1.0, 3.0
    };

    DenseMatrix A(data, 2);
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


    std::cout << "------------------------------------Testing an ill conditioned SPD sparse----------------------------------------------" << std::endl;
    std::string filename = std::string(PROJECT_ROOT_DIR) + "/SPD-sources/ex5_very_ill_conditioned.mtx";

    MTXMatrix ex5_matrix = read_mtx(filename);
    
    CSRMatrix csr_ex5(ex5_matrix);

    std::cout << "Read " << filename << " successful. \n CSR matrix created successful. n = " << csr_ex5.size() << ", nnz = " << csr_ex5.nnz() << std::endl;
    
    std::vector<double> true_solution(csr_ex5.size(), 1.0);
    std::vector<double> b_make_up(csr_ex5.size());

    csr_ex5.apply(true_solution.data(), b_make_up.data());
    std::vector<double> x_sparse(csr_ex5.size(), 0.0);

    CGResult sparse_result = cg(csr_ex5, b_make_up.data(), x_sparse.data(), 1e-12, 1e-12, 1000);
    print_result(sparse_result);

    std::vector<double> diff_vector(x_sparse.size(), 0.0);
    for (std::size_t i = 0; i < x_sparse.size(); i++)
    {
        diff_vector[i] = x_sparse[i] - true_solution[i];
    }

    std::cout << "||x - true_solution||_2 = " << two_norm(diff_vector.data(), diff_vector.size()) << ". " << std::endl;
    return 0;


}