#include "cg.hpp"
#include "mv_mult.hpp"
#include <vector>


double inner_product(const double* u, const double* v, int n)
{
    double output = 0.0;
    for(int i = 0; i < n; i++)
    {
        output += u[i] * v[i];
    }
    return output;
}

void cg(const double* A,  const double* b, double* x, int n, double atol, double rtol, int max_itr)
{
    // initialization
    std::vector<double> r(n);
    std::vector<double> p(n);
    std::vector<double> Ap(n);
    matvec(A, x, r.data(), n); // use r to temp store Ax_0
    for (int i = 0; i < n; i++)
    {
        r[i] = b[i] - r[i];
        p[i] = r[i]; // initial search direction set to be r0
    }

    double bb = inner_product(b, b, n);
    double rr = inner_product(r.data(), r.data(), n); // <r_j, r_j>

    for (int j = 0; j < max_itr; j++)
    {
        
        if(rr <= rtol * rtol * bb || rr <= atol * atol)
        {
            break;
        }
        matvec(A, p.data(), Ap.data(), n);

        // alpha_j = <r_j, r_j> / <Ap_j, p_j>
        double pAp = inner_product(Ap.data(), p.data(), n);
        double alpha = rr / pAp;

        // x_{j+1} = x_j + alpha_j * p_j
        for (int i = 0; i < n; i++)
        {
            x[i] = x[i] + alpha * p[i];
        }

        // r_{j+1} = r_j - alpha_j * Ap_j
        for (int i = 0; i < n; i++)
        {
            r[i] = r[i] - alpha * Ap[i];
        }

        double rr_new = inner_product(r.data(), r.data(), n); // <r_{j+1}, r_{j+1}>

        // beta_j = <r_{j+1}, r_{j+1}> / <r_j, r_j>
        double beta = rr_new / rr;

        // p_{j+1} = r_{j+1} + beta_j * p_j
        for (int i = 0; i < n; i++)
        {
            p[i] = r[i] + beta * p[i];
        }

        rr = rr_new;
        
    }






}