#include "sparse/csr_matrix.hpp"
#include "sparse/csr_spmv.hpp"

CSRMatrix::CSRMatrix(const MTXMatrix& matrix)
    : values_(matrix.entries.size()), 
      col_idx_(matrix.entries.size()),
      row_offsets_(matrix.rows + 1), 
      n_(matrix.rows)
    {
        build_from_mtx(matrix);
    }

int CSRMatrix::size() const
{
    return n_;
}

std::size_t CSRMatrix::nnz() const
{
    return values_.size();
}


void CSRMatrix::apply(const double* x, double* y) const
{
    csr_spmv(values_.data(), col_idx_.data(), row_offsets_.data(), x, y, n_);
}

void CSRMatrix::build_from_mtx(const MTXMatrix& matrix)
{
    std::vector<int> row_count(matrix.rows);
    for(std::size_t i = 0; i < matrix.entries.size(); i++)
    {
        const auto& entry = matrix.entries[i];
        values_[i] = entry.value;
        col_idx_[i] = entry.col;
        row_count[entry.row]++;
    }

    for(int i = 0; i < matrix.rows; i++)
    {
        row_offsets_[i + 1] = row_offsets_[i] + row_count[i]; 
    }
}