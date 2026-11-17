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

void do_physics();

Camera2D cam = {0};

const int width = 800;
const int height = 600;

vector<Particle> particles{};

int main() {
    InitWindow(width, height, "N-Body in C++");
    SetTargetFPS(60);
    cam.zoom = 1.0f;
    bool isPaused = false;

    Color colors[5] = { GREEN, RED, BLUE, YELLOW, WHITE };
    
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
    for (size_t i = 0; i < particles.size(); i++)
    {
        Particle *a = &particles[i];
        for (size_t j = i + 1; j < particles.size(); j++)
        {
            Particle *b = &particles[j];

            float distance = a->pos.distance(b->pos);
            float min_distance = a->radius + b->radius;
            if (distance >= min_distance) continue;
            
            vec2<float> ab = b->pos - a->pos;
            vec2<float> a_vel_direction = ab.reflect(a->vel).normalized();
            a->vel = a_vel_direction * a->vel.magnitude();
            
            vec2<float> ba = a->pos - b->pos;
            vec2<float> b_vel_direction = ba.reflect(b->vel).normalized();
            b->vel = b_vel_direction * b->vel.magnitude();
            
            // float overlap = min_distance - distance;
            // float half_overlap = overlap*0.5f;

            // float direction = ab.x > 0 ? -1 : 1;
            
            // ab.normalize();
            // float a_dot = ab.dot(a_vel_direction);
            // float a_cross = ab.cross(a_vel_direction);
            // float a_x = half_overlap*direction;
            // vec2<float> a_shift = a_vel_direction * (sqrt(pow(a_x, 2)+pow((a_x*a_cross)/a_dot, 2)));
            // a->pos += a_shift;
            
            // ba.normalize();
            // float b_dot = ba.dot(b_vel_direction);
            // float b_cross = ba.cross(b_vel_direction);
            // float b_x = a_x * -1;
            // vec2<float> b_shift = b_vel_direction * (sqrt(pow(b_x, 2)+pow((b_x*b_cross)/b_dot, 2)));
            // b->pos += b_shift;
        }
    }
    
    for (auto& a : particles)
    {
        a.apply_force({ 0.f, 9.81f*FRAME_TIME});
        a.step_physics();
        a.process_walls(width, height);
    }
}