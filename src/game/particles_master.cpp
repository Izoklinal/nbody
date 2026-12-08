#include "../include/particles_master.hpp"

ParticlesMaster::ParticlesMaster(int screen_width, int screen_height, int cell_size, vector<Particle>& particles) : particles(particles) {
    this->cell_size = cell_size;
    this->width  = std::ceil((float)screen_width/this->cell_size);
    this->height = std::ceil((float)screen_height/this->cell_size);

    for (size_t i = 0; i < this->width*this->height; i++)
    {
        vector<Particle*> p{};
        this->master.push_back(p);
    }
}

void ParticlesMaster::clear() {
    for (auto& p : this->master)
    {
        p.clear();
    }
}

void ParticlesMaster::update() {
    for (auto& p : this->particles)
    {
        int x = p.pos.x / cell_size;
        int y = p.pos.y / cell_size;

        this->master[y*this->width+x].push_back(&p);
    }
}