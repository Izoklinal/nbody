/*

The next steps:
- Process particle collisions
- Try to add walls
- Add constraints
- Test gravity

*/

#include <iostream>
#include <vector>
#include "raylib.h"
#include "include/vmath.hpp"
#include "include/particle.hpp"

using namespace vmath;
using namespace std;

#define FRAME_TIME 1.f/60.f*10.f

Camera2D cam = {0};

const int width = 800;
const int height = 600;

int main() {
    InitWindow(width, height, "N-Body in C++");
    SetTargetFPS(60);
    cam.zoom = 1.0f;
    
    vector<Particle> particles{};
    for (size_t i = 0; i < 2; i++)
    {
        Particle a{};
        a.pos = vec2<float>{50.f + i*60, 50.f + i * 10.f};
        a.mass = 10.0f;
        a.radius = 20.0f;
        particles.push_back(a);
    }

    particles[0].apply_force({50.f, 50.f});

    while(!WindowShouldClose()) {
        BeginDrawing();
        BeginMode2D(cam);
        {
            ClearBackground(BLACK);
            for (auto& a : particles)
            {
                DrawCircle(a.pos.x, a.pos.y, a.radius, GREEN);
            }
        }
        EndMode2D();
        EndDrawing();

        for (auto& a : particles)
        {
            a.apply_force({ 0.f, 9.81f*FRAME_TIME});
            a.step_physics();
            a.process_walls(width, height);
        }

        for (size_t i = 0; i < particles.size(); i++)
        {
            Particle a = particles[i];
            for (size_t j = i + 1; j < particles.size(); j++)
            {
                Particle b = particles[j];
                if (a.pos.distance(b.pos) > a.radius + b.radius) continue;

                // b relative to a
                vec2<float> b_rel2_a = b.pos - a.pos;
                vec2<float> reflected = b_rel2_a.reflect(a.vel);
                a.vel = reflected;
                a.apply_force(reflected.normalized() * 200.f);
            }
        }
    }

    CloseWindow();

    return 0;
}