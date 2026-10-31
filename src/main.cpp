#include <iostream>
#include "raylib.h"
#include "include/vmath.hpp"

using namespace vmath;

#define FRAME_TIME 1.f/60.f

Camera2D cam = {0};

class Particle {
public:
    vec2<float> pos;
    vec2<float> acc;
    vec2<float> vel;
    vec2<float> force;
    float mass;
    float radius;

    void clear_force() {
        this->force.null();
    }

    void clear_acc() {
        this->acc.null();
    }

    void clear_frame_physics() {
        clear_force();
        clear_acc();
    }

    void apply_force(vec2<float> force) {
        this->force += force;
    }

    void force_to_acc() {
        this->acc += force / mass;
    }

    void acc_to_vel() {
        this->vel += this->acc;
    }

    void update_pos() {
        this->pos += this->vel;
    }
};

int main() {
    InitWindow(800, 600, "N-Body in C++");
    SetTargetFPS(60);
    cam.zoom = 1.0f;
    
    Particle a{};
    a.pos = vec2<float>{400.f, 30.f};
    a.mass = 10.0f;
    a.radius = 20.0f;

    while(!WindowShouldClose()) {
        BeginDrawing();
        BeginMode2D(cam);
        {
            ClearBackground(BLACK);
            DrawCircle(400.f, 30.f, a.radius, GRAY);
            DrawCircle(a.pos.x, a.pos.y, a.radius, RED);
        }
        EndMode2D();
        EndDrawing();

        a.apply_force({ 0.f, 9.81f*FRAME_TIME});
        a.force_to_acc();
        a.acc_to_vel();
        a.update_pos();
        a.clear_frame_physics();

        if (a.pos.y + a.radius >= 600) {
            a.vel.y *= -1;
            a.pos.y = 600.f - a.radius;
        }
    }

    CloseWindow();

    return 0;
}