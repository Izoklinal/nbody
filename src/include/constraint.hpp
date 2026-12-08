#pragma once

#include "particle.hpp"

class Particle;

class Constraint {
public:
    Particle *a;
    Particle *b;
    float distance;
    float resilience;
    float damping;

    void draw();

    Particle* get_opposite(Particle *p);
    void resolve();
};