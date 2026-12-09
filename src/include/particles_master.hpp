#pragma once

#include <vector>
#include <thread>
#include "particle.hpp"

using namespace std;

class ParticlesMaster {
private:
    vector<Particle>& particles;
    void clear_process(int start, int end);
    void update_process(int start, int end);
public:
    vector< vector<Particle*> > master{};
    int width;
    int height;
    int cell_size;

    ParticlesMaster(int screen_width, int screen_height, int cell_size, vector<Particle>& particles);
    void clear();
    void update();
    void process_collisions();
};