/*
TODO:
- Fix the wall collision
- Fix the velocity problem (sometimes velocity's too big)
- Create ThreadPool
- Use threads to apply_force and process the walls (it's all
iterative functions, perfect for optimizations)
- Create Game class, where we will store all the main information, e.g.
screen size, frame time, pm e.t.c.
- Add walls, that can be attached to particles. This way we can create
more complicated structures
- Rewrite process_collision function. Make it in threads
*/

#include <iostream>
#include <print>
#include <optional>
#include <string>
#include <cstdlib>

#include <vector>
#include <functional>
#include <queue>
#include <thread>
#include <mutex>
#include <condition_variable>

#include "raylib.h"
#include "include/globals.hpp"
#include "include/vmath.hpp"
#include "include/particle.hpp"
#include "include/particles_master.hpp"
#include "include/constraint.hpp"
#include "include/thread_pool.hpp"
#include "include/datasets/dataset_damp.hpp"

using namespace vmath;
using namespace std;

#define FRAME_TIME 1/60*2.5

void do_physics();

Camera2D cam = {0};

const int width = 16*90;
const int height = 9*90;

const int cell_size = 10;

vector<Particle> particles{};
vector<Constraint> constraints{};
optional<ParticlesMaster> pm;

int main() {
    InitWindow(width, height, "N-Body in C++");
    SetTargetFPS(60);
    cam.zoom = 1.0f;
    bool isPaused = !true;
    ThreadPool pool(8);
    pm.emplace(pool, width, height, cell_size, particles);

    float radius = 1;
    for (float y = 0; y < 100; y++) {
        for (float x = 0; x < 200; x++) {
            Particle p1{0};
            p1.pos = { radius*2 + x*radius*4, radius*2 + y*radius*4 };
            p1.color = RED;
            p1.mass = 1;
            p1.radius = radius;
            particles.push_back(p1);
        }
    }
    particles[0].apply_force({ 10, 10 });

    pm->update();

    size_t particles_count = particles.size();
    while(!WindowShouldClose()) {
        BeginDrawing();
        BeginMode2D(cam);
        {
            ClearBackground(BLACK);
            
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
    pm->clear();
    pm->update();

    for (auto& c : constraints) {
        c.resolve();
    }
 
    for (auto& p : particles) {
        // p.apply_force({ 0.f, 9.81f*FRAME_TIME});
        p.step_physics();
        p.process_walls(width, height);
    }

    pm->process_collisions();
}