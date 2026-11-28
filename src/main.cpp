/*
TODO:
- Figure out why both t's can be < 0 or > 1
- Fix the wall collision
- Add step back to controlls
- Test on atleast 10 particles if everythings okay
*/

#include <iostream>
#include <print>
#include <vector>
#include <string>
#include <cstdlib>
#include "raylib.h"
#include "include/vmath.hpp"
#include "include/particle.hpp"

using namespace vmath;
using namespace std;

#define FRAME_TIME 1/60*2.5
#define E 1.0f

void do_physics();

Camera2D cam = {0};

const int width = 800;
const int height = 600;

vector<Particle> particles{};

int main() {
    InitWindow(width, height, "N-Body in C++");
    SetTargetFPS(60);
    cam.zoom = 1.0f;
    bool isPaused = true;

    float radius = 5;
    for (float y = 0; y < 20; y++)
    {
        for (float x = 0; x < 30; x++)
        {
            Particle p{0};
            p.pos = { 30 + y + x * radius*4, 30 + x + y * radius*4 };
            p.color = RED;
            p.mass = 2;
            p.radius = radius;
            particles.push_back(p);
        }
    }

    particles[0].apply_force({ 50, 50 });
    
    while(!WindowShouldClose()) {
        BeginDrawing();
        BeginMode2D(cam);
        {
            ClearBackground(BLACK);

            float min = 0;
            float max = 0;
            for (auto& a : particles)
            {
                float t = a.vel.magnitude();
                if (t > max) {
                    max = t;
                }

                if (t < min) {
                    min = t;
                }
            }

            for (auto& a : particles)
            {
                Color c = { 255, 0, 0, a.vel.magnitude()/max*255 };
                DrawCircle(a.pos.x, a.pos.y, a.radius, c);
                vec2<float> dir = a.vel * 1;
                // DrawLine(a.pos.x, a.pos.y, a.pos.x + dir.x, a.pos.y + dir.y, WHITE);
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
        // a.apply_force({ 0.f, 9.81f*FRAME_TIME});
        a.step_physics();
        a.process_walls(width, height);
    }
    
    for (size_t i = 0; i < particles.size(); i++)
    {
        Particle *p_a = &particles[i];
        for (size_t j = i + 1; j < particles.size(); j++)
        {
            Particle *p_b = &particles[j];

            float distance = p_a->pos.distance(p_b->pos);
            float r = p_a->radius + p_b->radius;
            if (distance > r) continue;

            // finding position of collision
            p_a->pos -= p_a->vel;
            p_b->pos -= p_b->vel;

            vec2<float> ab = p_b->pos - p_a->pos;
            vec2<float> d_vel = p_b->vel - p_a->vel;

            float a = d_vel.x*d_vel.x + d_vel.y*d_vel.y;
            float b = 2*(ab.x*d_vel.x + ab.y*d_vel.y);
            float c = ab.x*ab.x + ab.y*ab.y - r*r;

            float d = b*b - 4*a*c;
            float d_sqrt = sqrt(d);

            float t1 = (-b - d_sqrt) / (2*a); 
            float t2 = (-b + d_sqrt) / (2*a); 

            float t = t1;
            if (t < 0 || t > 1) {
                t = t2;
            }
            
            p_a->pos.lerp(p_a->vel, t);
            p_b->pos.lerp(p_b->vel, t);

            // colliding
            
            ab.normalize();
            float v_rel = vec2<float>::dot(p_b->vel - p_a->vel, ab);
            float momentum = (-(1+E)*v_rel)/(1/p_a->mass + 1/p_b->mass);

            p_a->vel -= ab * (momentum / p_a->mass);
            p_b->vel += ab * (momentum / p_b->mass);

            p_a->pos.lerp(p_a->vel, (1 - t));
            p_b->pos.lerp(p_b->vel, (1 - t));
        }
    }
}