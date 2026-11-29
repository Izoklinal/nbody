#include "../include/constraint.hpp"
#include "../include/particle.hpp"

Particle* Constraint::get_opposite(Particle *p) {
    if (p == a) {
        return b;
    } else {
        return a;
    }
}