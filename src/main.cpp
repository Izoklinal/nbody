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

    Particle p1{0};
    p1.pos = { 300, 100 };
    p1.color = RED;
    p1.mass = 1;
    p1.radius = 20;
    p1.apply_force({ 4, 10 });
    particles.push_back(p1);
    
    Particle p2{0};
    p2.pos = { 400, 400 };
    p2.color = BLUE;
    p2.mass = 1;
    p2.radius = 20;
    particles.push_back(p2);

    while(!WindowShouldClose()) {
        BeginDrawing();
        BeginMode2D(cam);
        {
            ClearBackground(BLACK);
            for (auto& a : particles)
            {
                DrawCircle(a.pos.x, a.pos.y, a.radius, a.color);
                vec2<float> dir = a.vel * 3;
                DrawLine(a.pos.x, a.pos.y, a.pos.x + dir.x, a.pos.y + dir.y, WHITE);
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
            if (distance > min_distance) continue;

            float overlap = min_distance - distance;

            vec2<float> a_pos = a->pos + (a->vel.normalized()*overlap * -0.5);
            vec2<float> ab = (b->pos - a->pos).normalized();
            a->vel = a->vel.reflect(ab) * -1;
            break;
        }
    }
    
    for (auto& a : particles)
    {
        // a.apply_force({ 0.f, 9.81f*FRAME_TIME});
        a.step_physics();
        a.process_walls(width, height);
    }
}