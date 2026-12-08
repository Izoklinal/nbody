#include "../include/constraint.hpp"
#include "../include/particle.hpp"

void Constraint::draw() {
    DrawLine(this->a->pos.x, this->a->pos.y, this->b->pos.x, this->b->pos.y, RED);
}

Particle* Constraint::get_opposite(Particle *p) {
    if (p == a) {
        return b;
    } else {
        return a;
    }
}

void Constraint::resolve() {
    vec2<float> ab = this->b->pos - this->a->pos;
    vec2<float> v_rel = this->b->vel - this->a->vel;

    float distance = ab.magnitude();
    float shift = distance - this->distance;

    ab.normalize();

    float f_res  = shift * this->resilience;
    float f_damp = vec2<float>::dot(ab, v_rel) * this->damping;

    vec2<float> f = ab * (f_res + f_damp);

    this->a->apply_force(f);
    f *= -1;
    this->b->apply_force(f);
}