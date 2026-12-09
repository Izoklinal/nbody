#include "raylib.h"
#include "../include/particle.hpp"
#include "../include/globals.hpp"

#define E 1.0f

void Particle::draw() {
    DrawCircle(this->pos.x, this->pos.y, this->radius, this->color);
}

void Particle::clear_force() {
    this->force.null();
}

void Particle::clear_acc() {
    this->acc.null();
}

void Particle::clear_frame_physics() {
    clear_force();
    clear_acc();
}

void Particle::apply_force(vec2<float> force) {
    this->force += force;
}

void Particle::force_to_acc() {
    this->acc += force / mass;
}

void Particle::acc_to_vel() {
    this->vel += this->acc;
}

void Particle::update_pos() {
    this->pos += this->vel;
}

void Particle::step_physics() {
    force_to_acc();
    acc_to_vel();
    update_pos();
    clear_frame_physics();
}

/*
I need to rewrite this function from scratch, 'cause right now you're
losing the momentum and it's definitly not good.
The commented code is the version, where I thought, that I solved the problem,
but in reality it only created null sutiation, which collapses the whole simulation
*/
void Particle::process_walls(int width, int height) {
    if (this->pos.y + this->radius >= height) {
        // this->pos -= this->vel;
        // float distance = height - (this->pos.y + this->radius);
        // float path_before = (this->vel.normalized() * distance).magnitude();
        // float whole_path = this->vel.magnitude();
        // float t = path_before / whole_path;
        // this->pos.lerp(this->vel, t);
        // this->vel.y *= -1;
        // this->pos.lerp(this->vel, (1 - t));

        this->vel.y *= -1;
        this->pos.y = height - this->radius;
    }

    if (this->pos.y - this->radius <= 0) {
        this->vel.y *= -1;
        this->pos.y = this->radius;
    }

    if (this->pos.x + this->radius >= width) {
        this->vel.x *= -1;
        this->pos.x = width - this->radius;
    }

    if (this->pos.x - this->radius <= 0) {
        this->vel.x *= -1;
        this->pos.x = this->radius;
    }
}

float Particle::collided_at(vec2<float> ab, vec2<float> d_vel, float r) {
    float a = d_vel.x*d_vel.x + d_vel.y*d_vel.y;
    float b = 2*(ab.x*d_vel.x + ab.y*d_vel.y);
    float c = ab.x*ab.x + ab.y*ab.y - r*r;

    float d = b*b - 4*a*c;
    float d_sqrt = sqrt(d);

    float t = (-b - d_sqrt) / (2*a); 
    if (t > 0 && t < 1) {
        return t;
    }
    t = (-b + d_sqrt) / (2*a); 
    if (t > 0 && t < 1) {
        return t;
    }
    return std::nanf("");
}

bool Particle::collide(Particle& a, Particle& b) {
    // This approach definitly have problems,
    // because we iterating and changing every particle
    // sequentially, not simulatniously.
    // Maybe the solution will be to have two arrays
    // of particles: before frame and at the end of it,
    // but it will 'cause performance issues
    a.pos -= a.vel;
    b.pos -= b.vel;

    vec2<float> ab = b.pos - a.pos;
    vec2<float> ab_norm = ab.normalized();
    vec2<float> d_vel = b.vel - a.vel;
    // Come up with better name
    float v_rel = vec2<float>::dot(ab_norm, d_vel);
    
    if (v_rel >= 0 || std::isnan(v_rel)) {
        a.pos += a.vel;
        b.pos += b.vel;
        return false;
    }

    float r = a.radius + b.radius;
    float t = collided_at(ab, d_vel, r);
    if (std::isnan(t)) {
        a.pos += a.vel;
        b.pos += b.vel;
        return false;
    }

    a.pos.lerp(a.vel, t);
    b.pos.lerp(b.vel, t);

    // Collision
    float momentum = (-(1+E)*v_rel)/(1/a.mass + 1/b.mass);

    a.vel -= ab_norm * (momentum / a.mass);
    b.vel += ab_norm * (momentum / b.mass);
    
    a.pos.lerp(a.vel, (1 - t));
    b.pos.lerp(b.vel, (1 - t));

    return true;
}