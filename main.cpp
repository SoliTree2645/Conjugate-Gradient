#include <iostream>
#include "mv_mult.hpp"
#include "cg.hpp"
#include <cmath>



int main()
{
    // 1. construct or import the linear system, i.e. SPD matrix A, vector b, and a binary signal CSR. 

    // 2. Initial guess x0

    // 3. call cg(...)

    // 4. print solution

    // 5. check residue, and also error if we know the true solution. 



    constexpr int n = 2;

    double A[n*n] = {
        4.0, 1.0, 
        1.0, 3.0
    };

    double b[n] = {
        1.0, 
        2.0
    };

    double x[n] = {
        0.0, 
        0.0
    };

    cg(A, b, x, n, 1e-12, 1e-12, 100);

    std::cout << "x = [" << x[0] << ", " << x[1] << "]" << std::endl;

    double Ax[n];
    matvec(A, x, Ax, n);
    double residual_squared = 0.0;

    for (int i = 0; i < n; ++i)
    {
        const double r = b[i] - Ax[i];
        residual_squared += r * r;
    }

    std::cout << "||b - Ax||_2 = "
              << std::sqrt(residual_squared)
              << std::endl;

    

    return 0;


}