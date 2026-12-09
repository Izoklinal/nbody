#pragma once

#include "vmath.hpp"
#include "constraint.hpp"
#include "raylib.h"

using namespace vmath;

class Constraint;

class Particle {
private:
    static float collided_at(vec2<float> ab, vec2<float> d_vel, float r);
public:
    vec2<float> pos;
    vec2<float> acc;
    vec2<float> vel;
    vec2<float> force;
    float mass;
    float radius;
    Color color;
    Constraint *constraint;

    void draw();

    void clear_force();
    void clear_acc();
    void clear_frame_physics();

    void apply_force(vec2<float> force);
    void force_to_acc();
    void acc_to_vel();
    void update_pos();
    void step_physics();
    void process_walls(int width, int height);

    static bool resolve_collision(Particle *p_a, Particle *p_b);
    static bool collide(Particle& a, Particle& b);
};
