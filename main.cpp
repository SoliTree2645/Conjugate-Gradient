#include <iostream>
#include "mv_mult.hpp"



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

    double x[n] = {
        1.0, 
        2.0
    };

    double y[n] = {};

    matvec(A, x, y, n);

    std::cout << "y = [" << y[0] << ", " << y[1] << "]" << std::endl;

    return 0;


}