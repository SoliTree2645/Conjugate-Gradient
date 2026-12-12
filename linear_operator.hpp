#pragma once

class LinearOperator
{
public:
    virtual ~LinearOperator() = default;

    virtual int size() const = 0;

    virtual void apply(const double* x, double* y) const = 0;
};