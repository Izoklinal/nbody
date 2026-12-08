/*
TODO:
- Fix the wall collision
- Come up with hash tables and improve simulation to handle at least 10k particles
- Fix the velocity problem (sometimes velocity's too big)
- Fix nan problem in collision resolver
*/

#include <iostream>
#include <print>
#include <vector>
#include <string>
#include <cstdlib>
#include "raylib.h"
#include "include/globals.hpp"
#include "include/vmath.hpp"
#include "include/particle.hpp"
#include "include/constraint.hpp"
#include "include/datasets/dataset_damp.hpp"

using namespace vmath;
using namespace std;

#define FRAME_TIME 1/60*2.5

void do_physics();

Camera2D cam = {0};

const int width = 16*80;
const int height = 9*80;

const int cell_size = 20;

vector<Particle> particles{};
vector<Constraint> constraints{};

vector< vector<Particle*> > particles_master{};
int pm_x = 0;
int pm_y = 0;
int pm_size = 0;
void init_particles_master() {
    pm_x = std::ceil((float)width/cell_size);
    pm_y = std::ceil((float)height/cell_size);

    pm_size = pm_x*pm_y;

    for (size_t i = 0; i < pm_size; i++)
    {
        vector<Particle*> p{};
        particles_master.push_back(p);
    }
}

void clear_particles_master() {
    for (auto& p : particles_master)
    {
        p.clear();
    }
}

void update_particles_master() {
    for (auto& p : particles)
    {
        int x = p.pos.x / cell_size;
        int y = p.pos.y / cell_size;

        particles_master[y*pm_x+x].push_back(&p);
    }
}

int main() {
    InitWindow(width, height, "N-Body in C++");
    SetTargetFPS(60);
    cam.zoom = 1.0f;
    bool isPaused = !true;
    init_particles_master();

    float radius = 2;
    for (float y = 0; y < 50; y++) {
        for (float x = 0; x < 100; x++) {
            Particle p1{0};
            p1.pos = { radius*2 + x*radius*4, radius*2 + y*radius*4 };
            p1.color = RED;
            p1.mass = 1;
            p1.radius = radius;
            particles.push_back(p1);
        }
    }
    particles[0].apply_force({ 10, 10 });

    update_particles_master();

    size_t particles_count = particles.size();
    while(!WindowShouldClose()) {
        BeginDrawing();
        BeginMode2D(cam);
        {
            ClearBackground(BLACK);

            for (size_t x = 0; x < width; x += cell_size)
            {
                DrawLine(x, 0, x, height, { 255, 255, 255, 100 });
            }
            
            for (size_t y = 0; y < height; y += cell_size)
            {
                DrawLine(0, y, width, y, { 255, 255, 255, 100 });
            }
            

            for (auto& constr : constraints) {
                constr.draw();
            }
            
            for (auto& a : particles) {
                a.draw();
            }

            DrawRectangle(0, 0, 250, 80, { 0, 0, 0, 150 });

            int fps = GetFPS();
            string text = std::format("FPS: {}\nparticles count: {}\niteration: {}", fps, particles_count, iteration);
            DrawText(text.c_str(), 10, 10, 20, WHITE);
        }
        EndMode2D();

        if (IsKeyPressed(KEY_SPACE)) {
            isPaused = !isPaused;
        }

        if (IsKeyPressed(KEY_W)) {
            do_physics();
            iteration++;
        }

        if (!isPaused) {
            do_physics();
            iteration++;
        }

        EndDrawing();
    }

    CloseWindow();

    return 0;
}

void do_physics() {
    // clear_particles_master();
    // update_particles_master();

    for (auto& c : constraints) {
        c.resolve();
    }
 
    for (auto& p : particles) {
        // p.apply_force({ 0.f, 9.81f*FRAME_TIME});
        p.step_physics();
        p.process_walls(width, height);
    }

    for (size_t i = 0; i < particles.size(); i++) {
        Particle *p_a = &particles[i];

        int px = p_a->pos.x / cell_size;
        int py = p_a->pos.y / cell_size;

        for (int dx = -1; dx < 1; dx++)
        {
            int _x = std::clamp(px + dx, 0, pm_x);
            for (int dy = -1; dy < 1; dy++)
            {
                int _y = std::clamp(py + dy, 0, pm_y);

                int coord = _y*pm_x+_x;

                for (size_t j = 0; j < particles_master[coord].size(); j++)
                {
                    Particle *p_b = particles_master[coord][j];

                    if (p_b == p_a) continue;
                    Particle::resolve_collision(p_a, p_b);
                }
            }
        }
    }
    
    // for (size_t i = 0; i < particles.size(); i++) {
    //     Particle *p_a = &particles[i];
    //     for (size_t j = i + 1; j < particles.size(); j++) {
    //         Particle *p_b = &particles[j];
    //         Particle::resolve_collision(p_a, p_b);
    //     }
    // }
}