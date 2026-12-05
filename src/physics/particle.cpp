#include "../include/particle.hpp"
#include "../include/globals.hpp"

#define E 1.0f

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

bool Particle::resolve_collision(Particle *p_a, Particle *p_b) {
    float distance = p_a->pos.distance(p_b->pos);
    float r = p_a->radius + p_b->radius;
    if (distance > r) return false;

    // finding position of collision
    p_a->pos -= p_a->vel;
    p_b->pos -= p_b->vel;

    vec2<float> ab = p_b->pos - p_a->pos;
    vec2<float> d_vel = p_b->vel - p_a->vel;

    float a = d_vel.x*d_vel.x + d_vel.y*d_vel.y;
    float b = 2*(ab.x*d_vel.x + ab.y*d_vel.y);
    float c = ab.x*ab.x + ab.y*ab.y - r*r;

    float d = b*b - 4*a*c;
    float d_sqrt = sqrt(d);

    float t1 = (-b - d_sqrt) / (2*a); 
    float t2 = (-b + d_sqrt) / (2*a); 

    float t = t1;
    if (t < 0 || t > 1) {
        t = t2;
    }
    
    p_a->pos.lerp(p_a->vel, t);
    p_b->pos.lerp(p_b->vel, t);

    // collision
    ab.normalize();
    float v_rel = vec2<float>::dot(p_b->vel - p_a->vel, ab);
    float momentum = (-(1+E)*v_rel)/(1/p_a->mass + 1/p_b->mass);

    p_a->vel -= ab * (momentum / p_a->mass);
    p_b->vel += ab * (momentum / p_b->mass);

    p_a->pos.lerp(p_a->vel, (1 - t));
    p_b->pos.lerp(p_b->vel, (1 - t));

    return true;
}