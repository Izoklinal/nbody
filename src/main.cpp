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

    // for (float y = 0; y < 10; y++)
    // {
    //     for (float x = 0; x < 10; x++)
    //     {
    //         Particle p1{0};
    //         p1.pos = { 30 + y + x * 40, 30 + x + y * 40 };
    //         p1.color = RED;
    //         p1.mass = 2;
    //         p1.radius = 10;
    //         // p1.apply_force({10, 0});
    //         particles.push_back(p1);
    //     }
        
    // }
    

    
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

        Constraint c01{0};
        c01.a = &particles[0];
        c01.b = &particles[1];
        c01.distance = 100;
        c01.strong = strong;
        constraints.push_back(c01);

        Constraint c03{0};
        c03.a = &particles[0];
        c03.b = &particles[3];
        c03.distance = 141.42;
        c03.strong = strong;
        constraints.push_back(c03);
        
        Constraint c13{0};
        c13.a = &particles[1];
        c13.b = &particles[3];
        c13.distance = 100;
        c13.strong = strong;
        constraints.push_back(c13);
        
        Constraint c12{0};
        c12.a = &particles[1];
        c12.b = &particles[2];
        c12.distance = 141.42;
        c12.strong = strong;
        constraints.push_back(c12);
        
        Constraint c32{0};
        c32.a = &particles[3];
        c32.b = &particles[2];
        c32.distance = 100;
        c32.strong = strong;
        constraints.push_back(c32);
        
        Constraint c20{0};
        c20.a = &particles[2];
        c20.b = &particles[0];
        c20.distance = 100;
        c20.strong = strong;
        constraints.push_back(c20);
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