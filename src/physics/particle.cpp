#include "../include/particle.hpp"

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
        this->pos -= this->vel;
        float distance = height - (this->pos.y + this->radius);
        float path_before = (this->vel.normalized() * distance).magnitude();
        float whole_path = this->vel.magnitude();
        float t = path_before / whole_path;
        this->pos.lerp(this->vel, t);
        this->vel.y *= -1;
        this->pos.lerp(this->vel, (1 - t));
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
