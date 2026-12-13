#pragma once
#include <vector>
#include <string>


struct MTXEntry 
{
    int row;
    int col;
    double value;
};

struct MTXMatrix
{
    int rows;
    int cols;
    int stored_nnz;

    bool symmetric;


    std::vector<MTXEntry> entries;
};

MTXMatrix read_mtx(const std::string& filename);