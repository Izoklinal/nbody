#pragma once

#include <vector>
#include "particle.hpp"

using namespace std;

class ParticlesMaster {
private:
    vector<Particle>& particles;
public:
    vector< vector<Particle*> > master{};
    int width;
    int height;
    int cell_size;

    ParticlesMaster(int screen_width, int screen_height, int cell_size, vector<Particle>& particles);
    void clear();
    void update();
};