#pragma once

#include <vector>
#include "../particle.hpp"
#include "../constraint.hpp"

class IDataset {
public:
    virtual ~IDataset() = default;
    virtual void generate(std::vector<Particle> *particles, std::vector<Constraint> *constraints) = 0;
};