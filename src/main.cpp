/*
TODO:
- Figure out why both t's can be < 0 or > 1
- Process mass and impulse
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
    bool isPaused = false;

    Particle p1{0};
    p1.pos = { 100, 100 };
    p1.color = RED;
    p1.mass = 2;
    p1.radius = 40;
    p1.apply_force({ 10, 0 });
    particles.push_back(p1);
    
    Particle p2{0};
    p2.pos = { 500, 100 };
    p2.color = GREEN;
    p2.mass = 1;
    p2.radius = 20;
    p2.apply_force({ -20, 0 });
    particles.push_back(p2);
    
    while(!WindowShouldClose()) {
        BeginDrawing();
        BeginMode2D(cam);
        {
            ClearBackground(BLACK);
            // float mom = 0;
            for (auto& a : particles)
            {
                DrawCircle(a.pos.x, a.pos.y, a.radius, a.color);
                vec2<float> dir = a.vel * 3;
                DrawLine(a.pos.x, a.pos.y, a.pos.x + dir.x, a.pos.y + dir.y, WHITE);

                // mom += (a.vel*a.mass).magnitude();
            }

            // std::string message = std::format("Momentum: {:.2f}", mom);
            // DrawText(message.c_str(), 20, 20, 30, RED);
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
        Particle *a_part = &particles[i];
        for (size_t j = i + 1; j < particles.size(); j++)
        {
            Particle *b_part = &particles[j];

            float distance = a_part->pos.distance(b_part->pos);
            float r = a_part->radius + b_part->radius;
            if (distance > r) continue;

            // finding position of collision
            a_part->pos -= a_part->vel;
            b_part->pos -= b_part->vel;

            vec2<float> ab = b_part->pos - a_part->pos;
            vec2<float> d_vel = b_part->vel - a_part->vel;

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
            
            a_part->pos.lerp(a_part->vel, t);
            b_part->pos.lerp(b_part->vel, t);

            // colliding
            
            ab.normalize();
            float v_rel = vec2<float>::dot((b_part->vel - a_part->vel), ab);
            
            float momentum = (-(1+E)*v_rel)/(1/a_part->mass + 1/b_part->mass);
            a_part->vel -= ab * (momentum / a_part->mass);
            b_part->vel += ab * (momentum / b_part->mass);
            
            a_part->pos.lerp(a_part->vel, (1 - t));
            b_part->pos.lerp(b_part->vel, (1 - t));
        }
    }
}