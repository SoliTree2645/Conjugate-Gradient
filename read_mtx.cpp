#include <fstream>
#include <stdexcept>
#include <algorithm>
#include "read_mtx.hpp"



MTXMatrix read_mtx(const std::string& filename)
{
    std::ifstream file(filename);

    if(!file.is_open())
    {
        throw std::runtime_error("Fail to open file: " + filename); 
    }

    MTXMatrix matrix{};
    std::string line;


    std::getline(file, line);
    if (line.find("%%MatrixMarket") != 0)
    {
        throw std::runtime_error("Invalid Matrix Market file");
    }

    matrix.symmetric = (line.find("symmetric") != std::string::npos);
    if (!matrix.symmetric)
    {
        throw std::runtime_error("matrix must by symmetric");
    }

    while (file.peek() == '%')
    {
        std::getline(file, line);
    }

    file >> matrix.rows >> matrix.cols >> matrix.stored_nnz;
    if(matrix.rows != matrix.cols)
    {
        throw std::runtime_error("Matrix not square");
    }
    matrix.entries.reserve(matrix.stored_nnz);

    int row; 
    int col;
    double value;
    while(file >> row >> col >> value)
    {
        row--;
        col--;

        matrix.entries.push_back({row, col, value});
    }

    if(matrix.entries.size() != static_cast<std::size_t>(matrix.stored_nnz))
    {
        throw std::runtime_error("File read incomplete: number of entries does not match stored_nnz");
    }

    const std::size_t original_size = matrix.entries.size();
    matrix.entries.reserve(2 * original_size);
    for (std::size_t i = 0; i < original_size; i++)
    {
        const auto& entry = matrix.entries[i];

        if(entry.row != entry.col)
        {
            matrix.entries.push_back({entry.col, entry.row, entry.value});
        }
    }

    std::sort(matrix.entries.begin(), matrix.entries.end(), 
        [](const MTXEntry& a, const MTXEntry& b)
        {
            if(a.row == b.row){return a.col < b.col;}

            return a.row < b.row;
        }
    );

    return matrix; 
}