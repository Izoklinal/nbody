#pragma once

#include "particle.hpp"

class Particle;

class Constraint {
public:
    Particle *a;
    Particle *b;
    float distance;
    float strong;

    Particle* get_opposite(Particle *p);
};