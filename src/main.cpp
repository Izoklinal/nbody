/*
TODO:
- Fix the wall collision
- Add constraints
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

using namespace vmath;
using namespace std;

#define FRAME_TIME 1/60*2.5

void do_physics();

Camera2D cam = {0};

const int width = 800;
const int height = 600;

vector<Particle> particles{};

int main() {
    InitWindow(width, height, "N-Body in C++");
    SetTargetFPS(60);
    cam.zoom = 1.0f;
    bool isPaused = !true;

    float radius = 20;

    Particle p{0};
    p.pos = { 100, 100 };
    p.color = RED;
    p.mass = 2;
    p.radius = radius;
    particles.push_back(p);

    Particle p1{0};
    p1.pos = { 200, 100 };
    p1.color = GREEN;
    p1.mass = INFINITY;
    p1.radius = radius/2;
    particles.push_back(p1);

    Constraint c{0};
    c.a = &particles[0];
    c.b = &particles[1];
    c.distance = 100;
    c.strong = 1;

    particles[0].constraint = &c;
    particles[1].constraint = &c;
  
    while(!WindowShouldClose()) {
        BeginDrawing();
        BeginMode2D(cam);
        {
            ClearBackground(BLACK);

            for (auto& a : particles)
            {
                DrawCircle(a.pos.x, a.pos.y, a.radius, a.color);
                if (a.constraint != nullptr) {
                    Particle *b = a.constraint->get_opposite(&a);
                    DrawLine(a.pos.x, a.pos.y, b->pos.x, b->pos.y, RED);
                }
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
    for (auto& a : particles)
    {
        a.apply_force({ 0.f, 9.81f*FRAME_TIME});
        a.step_physics();
        a.process_walls(width, height);
    }
    
    for (size_t i = 0; i < particles.size(); i++)
    {
        Particle *p_a = &particles[i];
        for (size_t j = i + 1; j < particles.size(); j++)
        {
            Particle *p_b = &particles[j];
            Particle::resolve_collision(p_a, p_b);
        }
    }
}