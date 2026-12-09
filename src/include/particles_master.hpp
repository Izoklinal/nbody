#pragma once

#include <vector>
#include <thread>
#include "particle.hpp"
#include "thread_pool.hpp"

using namespace std;

class ParticlesMaster {
private:
    ThreadPool& pool;
    vector<Particle>& particles;
    void clear_process(int start, int end);
    void update_process(int start, int end);
public:
    vector< vector<Particle*> > master{};
    int width;
    int height;
    int cell_size;

    ParticlesMaster(ThreadPool& pool, int screen_width, int screen_height, int cell_size, vector<Particle>& particles);
    void clear();
    void update();
    void process_collisions();
};