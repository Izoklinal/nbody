/*

The next steps:
- Process particle collisions
- Try to add walls
- Add constraints
- Test gravity

*/

#include <iostream>
#include <vector>
#include <cstdlib>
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

    Color colors[5] = { GREEN, RED, BLUE, YELLOW, WHITE };
    
    vector<Particle> particles{};
    for (size_t i = 0; i < 10; i++)
    {
        Particle a{};
        a.pos = vec2<float>{50.f + i*60, 50.f + i * 10.f};
        a.mass = 10.0f;
        a.radius = 20.0f;
        a.color = colors[0];
        particles.push_back(a);
    }

    particles[0].apply_force({50.f, 50.f});
    particles[0].color = RED;

    while(!WindowShouldClose()) {
        BeginDrawing();
        BeginMode2D(cam);
        {
            ClearBackground(BLACK);
            for (auto& a : particles)
            {
                DrawCircle(a.pos.x, a.pos.y, a.radius, a.color);
                // vec2<float> dir = a.vel * 100;
                // DrawLine(a.pos.x, a.pos.y, a.pos.x + dir.x, a.pos.y + dir.y, GREEN);
            }
        }
        EndMode2D();
        
        for (size_t i = 0; i < particles.size(); i++)
        {
            Particle *a = &particles[i];
            for (size_t j = i + 1; j < particles.size(); j++)
            {
                Particle *b = &particles[j];
                float distance = a->pos.distance(b->pos);
                if (distance > a->radius + b->radius) continue;
                float d_distance = (a->radius + b->radius - distance)/2.f;
                
                vec2<float> b_to_a = b->pos - a->pos;
                a->pos += a->vel.normalized() * -1 * d_distance;
                vec2<float> a_reflected = b_to_a
                .reflect(a->vel)
                .normalized();
                a_reflected *= a->vel.magnitude();
                a->vel.x = a_reflected.x;
                a->vel.y = a_reflected.y;
                
                vec2<float> a_to_b = a->pos - b->pos;
                b->pos += b->vel.normalized() * -1 * d_distance;
                vec2<float> b_reflected = a_to_b
                .reflect(b->vel)
                .normalized();
                b_reflected *= b->vel.magnitude();
                b->vel.x = b_reflected.x;
                b->vel.y = b_reflected.y;
            }
        }
        
        for (auto& a : particles)
        {
            a.apply_force({ 0.f, 9.81f*FRAME_TIME});
            a.step_physics();
            a.process_walls(width, height);
        }

        EndDrawing();
    }

    CloseWindow();

    return 0;
}