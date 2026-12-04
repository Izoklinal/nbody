/*
TODO:
- Fix the wall collision
- Come up with hash tables and improve simulation to handle at least 10k particles
*/

#include <iostream>
#include <print>
#include <vector>
#include <string>
#include <cstdlib>
#include "raylib.h"
#include "include/vmath.hpp"
#include "include/particle.hpp"
#include "include/constraint.hpp"
#include "include/datasets/dataset_damp.hpp"

using namespace vmath;
using namespace std;

#define FRAME_TIME 1/60*2.5

void do_physics();

Camera2D cam = {0};

const int width = 800;
const int height = 600;

vector<Particle> particles{};
vector<Constraint> constraints{};

int main() {
    InitWindow(width, height, "N-Body in C++");
    SetTargetFPS(60);
    cam.zoom = 1.0f;
    bool isPaused = !true;
    
    DS_Damp dataset;
    dataset.generate(&particles, &constraints);
  
    while(!WindowShouldClose()) {
        BeginDrawing();
        BeginMode2D(cam);
        {
            ClearBackground(BLACK);

            for (auto& constr : constraints) {
                DrawLine(constr.a->pos.x, constr.a->pos.y, constr.b->pos.x, constr.b->pos.y, RED);
            }
            
            for (auto& a : particles) {
                DrawCircle(a.pos.x, a.pos.y, a.radius, a.color);
            }
        }
        EndMode2D();

        if (IsKeyPressed(KEY_SPACE)) {
            isPaused = !isPaused;
        }

        if (IsKeyPressed(KEY_W)) {
            do_physics();
        }

        if (!isPaused) {
            do_physics();
        }

        EndDrawing();
    }

    CloseWindow();

    return 0;
}

void do_physics() {
    for (auto& c : constraints) {
        c.resolve();
    }
 
    for (auto& a : particles) {
        a.apply_force({ 0.f, 9.81f*FRAME_TIME});
        a.apply_force({ 0.f, 9.81f*FRAME_TIME});
        a.step_physics();
        a.process_walls(width, height);
    }
    
    for (size_t i = 0; i < particles.size(); i++) {
        Particle *p_a = &particles[i];
        for (size_t j = i + 1; j < particles.size(); j++) {
            Particle *p_b = &particles[j];
            Particle::resolve_collision(p_a, p_b);
        }
    }
}