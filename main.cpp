#include <iostream>
#include <string>
#include <vector>
#include <cmath>
#include <chrono>
#include "dense/dense_matrix.hpp"
#include "sparse/csr_matrix.hpp"
#include "read_mtx.hpp"
#include "cg.hpp"

using Clock = std::chrono::high_resolution_clock;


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

void true_equals_one_test(const std::string& filename, const std::string& matrix_name, double atol, double rtol, int max_itr)
{
    std::cout << "----------------------------------------------------------------------------------------" << std::endl;
    std::cout << "--------------------Starts " << matrix_name << " true solution = 1 test ---------------------------" << std::endl;
    std::cout << "----------------------------------------------------------------------------------------" << std::endl;

    MTXMatrix full_matrix = read_mtx(filename);
    CSRMatrix csr_matrix(full_matrix);
    std::size_t n = csr_matrix.size();
    std::cout << "Read " << filename << " successful. \n CSR created successful. n = " << n << ", nnz = " << csr_matrix.nnz() << std::endl;
    std::vector<double> true_x(n, 1.0);
    std::vector<double> b(n);

    auto t0 = Clock::now();
    csr_matrix.apply(true_x.data(), b.data());
    auto t1 = Clock::now();

    std::vector<double> x(n, 0.0);

    auto t2 = Clock::now();
    CGResult result = cg(csr_matrix, b.data(), x.data(), atol, rtol, max_itr);
    auto t3 = Clock::now();
    print_result(result);

    std::vector<double> diff_vector(n, 0.0);
    for(std::size_t i = 0; i < n; i++)
    {
        diff_vector[i] = x[i] - true_x[i];
    }

    double make_up_true_time = std::chrono::duration<double>(t1 - t0).count();
    double solving_time = std::chrono::duration<double>(t3 - t2).count();


    std::cout << "||x - true_x|| = " << two_norm(diff_vector.data(), n) << ". " << std::endl;
    std::cout << "make up true_x time(one SpMV): " << make_up_true_time << "s. " << std::endl;
    std::cout << "CG solving time: " << solving_time << "s, per itr: " << solving_time / result.iterations << "s. " << std::endl;

    
}

int main()
{
    // 1. construct or import the linear system, i.e. SPD matrix A, vector b, and a binary signal CSR. 

    // 2. Initial guess x0

    // 3. call cg(...)

    // 4. print solution

    // 5. check residue, and also error if we know the true solution. 

    double atol = 1e-12;
    double rtol = 1e-12;
    
    std::string matrix_ex5 = std::string(PROJECT_ROOT_DIR) + "/SPD-sources/ex5_very_ill_conditioned.mtx";

    true_equals_one_test(matrix_ex5, "ex5", atol, rtol, 1000);

    
    std::string matrix_G2_circuit = std::string(PROJECT_ROOT_DIR) + "/SPD-sources/G2_circuit.mtx";

    true_equals_one_test(matrix_G2_circuit, "G2_circuit", atol, rtol, 10000);



    return 0;


}