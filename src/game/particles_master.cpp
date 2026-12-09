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

void ParticlesMaster::clear_process(int start, int end) {
    for (size_t i = start; i < end; i++)
    {
        this->master[i].clear();
    }
}

// we should have thread pool instead of this shit
void ParticlesMaster::clear() {
    int size = this->master.size();
    int middle = size / 2;

    thread t1 = thread(&ParticlesMaster::clear_process, this, 0, middle);
    thread t2 = thread(&ParticlesMaster::clear_process, this, middle, size);

    t1.join();
    t2.join();

    // old version
    // for (auto& p : this->master)
    // {
    //     p.clear();
    // }
}

void ParticlesMaster::update_process(int start, int end) {
    for (size_t i = start; i < end; i++)
    {
        int x = particles[i].pos.x / cell_size;
        int y = particles[i].pos.y / cell_size;

        this->master[y*this->width+x].push_back(&particles[i]);
    }
}

// we should have thread pool instead of this shit
void ParticlesMaster::update() {
    int size = this->particles.size();
    int middle = size / 2;

    thread t1 = thread(&ParticlesMaster::update_process, this, 0, middle);
    thread t2 = thread(&ParticlesMaster::update_process, this, middle, size);

    t1.join();
    t2.join();

    // old version
    // for (auto& p : this->particles)
    // {
    //     int x = p.pos.x / cell_size;
    //     int y = p.pos.y / cell_size;

    //     this->master[y*this->width+x].push_back(&p);
    // }
}

void ParticlesMaster::process_collisions() {
    for (size_t i = 0; i < particles.size(); i++) {
        Particle *a = &particles[i];

        int px = a->pos.x / cell_size;
        int py = a->pos.y / cell_size;

        for (int dx = -1; dx < 1; dx++)
        {
            int _x = std::clamp(px + dx, 0, this->width);
            for (int dy = -1; dy < 1; dy++)
            {
                int _y = std::clamp(py + dy, 0, this->height);

                int coord = _y*this->width+_x;

                for (size_t j = 0; j < this->master[coord].size(); j++)
                {
                    Particle *b = this->master[coord][j];
                    if (b == a) continue;
                    Particle::collide(*a, *b);
                }
            }
        }
    }
}