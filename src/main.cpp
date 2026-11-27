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
#include <cstdlib>
#include "raylib.h"
#include "include/vmath.hpp"
#include "include/particle.hpp"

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
    bool isPaused = false;

    Particle p1{0};
    p1.pos = { 100, 100 };
    p1.color = RED;
    p1.mass = 1;
    p1.radius = 20;
    p1.apply_force({ 5, 0 });
    particles.push_back(p1);
    
    Particle p2{0};
    p2.pos = { 500, 100 };
    p2.color = GREEN;
    p2.mass = 1;
    p2.radius = 20;
    // p2.apply_force({ -5, 0 });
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
    for (auto& a : particles)
    {
        // a.apply_force({ 0.f, 9.81f*FRAME_TIME});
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

            vec2<float> d_pos = b_part->pos - a_part->pos;
            vec2<float> d_vel = b_part->vel - a_part->vel;

            float a = d_vel.x*d_vel.x + d_vel.y*d_vel.y;
            float b = 2*(d_pos.x*d_vel.x + d_pos.y*d_vel.y);
            float c = d_pos.x*d_pos.x + d_pos.y*d_pos.y - r*r;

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

            float m = a_part->mass + b_part->mass;
            vec2<float> p = a_part->vel*a_part->mass + b_part->vel*b_part->mass;

            vec2<float> pa = p * (b_part->mass / m);
            vec2<float> pb = p - pa;

            vec2<float> d_va = pa / a_part->mass;
            vec2<float> d_vb = pb / b_part->mass;

            vec2<float> ab = b_part->pos - a_part->pos;
            vec2<float> ba = a_part->pos - b_part->pos;

            // float 
            float ab_avel_dot = vec2<float>::dot(ab, a_part->vel);
            float ba_bvel_dot = vec2<float>::dot(ba, b_part->vel);

            if (ab_avel_dot > 0) {
                d_va *= -1;
            }

            if (ba_bvel_dot > 0) {
                d_vb *= -1;
            }

            a_part->vel += d_va;
            b_part->vel += d_vb;

            //////////////////////

            // vec2<float> a_raw_vel = b_part->vel * (b_part->mass / a_part->mass);
            // vec2<float> b_raw_vel = a_part->vel * (a_part->mass / b_part->mass);
            
            // vec2<float> direction_ab = a_part->pos.direction(b_part->pos);

            // float avel_b_dot = a_raw_vel.normalized().dot(direction_ab);
            // direction_ab *= -1;
            // float bvel_a_dot = b_raw_vel.normalized().dot(direction_ab);

            // float a_raw_vel_mag = a_raw_vel.magnitude();
            // float b_raw_vel_mag = b_raw_vel.magnitude();
            
            // direction_ab *= -1;
            // a_part->vel += (direction_ab * (a_raw_vel_mag * avel_b_dot));
            // direction_ab *= -1;
            // b_part->vel += (direction_ab * (b_raw_vel_mag * bvel_a_dot));

            // a_part->pos.lerp(a_part->vel, 1-t);
            // b_part->pos.lerp(b_part->vel, 1-t);

            ///////////////////

            // vec2<float> ab = (d_pos).normalized();
            // a_part->vel = a_part->vel.reflect(ab) * -1;
            // ab *= -1;
            // b_part->vel = b_part->vel.reflect(ab) * -1;
            
        }
    }
}