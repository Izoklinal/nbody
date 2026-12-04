#pragma once

#include "idataset.hpp"

class DS_Damp : public IDataset {
public:
    void generate(std::vector<Particle> *particles, std::vector<Constraint> *constraints) override;
};