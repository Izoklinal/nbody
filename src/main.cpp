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
vector<Constraint> constraints{};

int main() {
    InitWindow(width, height, "N-Body in C++");
    SetTargetFPS(60);
    cam.zoom = 1.0f;
    bool isPaused = !true;

    
    {
        float radius = 10;

        Particle p1{0};
        p1.pos = { 100, 100 };
        p1.color = RED;
        p1.mass = 2;
        p1.radius = radius;
        p1.apply_force({10, 0});
        particles.push_back(p1);

        Particle p2{0};
        p2.pos = { 200, 100 };
        p2.color = GREEN;
        p2.mass = 2;
        p2.radius = radius;
        particles.push_back(p2);

        Particle p3{0};
        p3.pos = { 100, 200 };
        p3.color = BLUE;
        p3.mass = 2;
        p3.radius = radius;
        particles.push_back(p3);

        Particle p4{0};
        p4.pos = { 200, 200 };
        p4.color = ORANGE;
        p4.mass = 2;
        p4.radius = radius;
        particles.push_back(p4);
    }

    {
        float strong = 1;

        Constraint c1{0};
        c1.a = &particles[0];
        c1.b = &particles[1];
        c1.distance = 100;
        c1.strong = strong;
        constraints.push_back(c1);
        
        Constraint c2{0};
        c2.a = &particles[1];
        c2.b = &particles[3];
        c2.distance = 100;
        c2.strong = strong;
        constraints.push_back(c2);
        
        Constraint c3{0};
        c3.a = &particles[3];
        c3.b = &particles[2];
        c3.distance = 100;
        c3.strong = strong;
        constraints.push_back(c3);
        
        Constraint c4{0};
        c4.a = &particles[2];
        c4.b = &particles[0];
        c4.distance = 100;
        c4.strong = strong;
        constraints.push_back(c4);
    }

    {
        particles[0].constraint = &constraints[0];
        particles[2].constraint = &constraints[0];
    
        particles[2].constraint = &constraints[1];
        particles[1].constraint = &constraints[1];
    }
  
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
        vec2<float> ab = c.b->pos - c.a->pos;
        float distance = ab.magnitude();
        float shift = distance - c.distance;
        vec2<float> f = ab.normalized() * shift * c.strong;
        c.a->apply_force(f);
        f *= -1;
        c.b->apply_force(f);
    }
 
    for (auto& a : particles) {
        // a.apply_force({ 0.f, 9.81f*FRAME_TIME});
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