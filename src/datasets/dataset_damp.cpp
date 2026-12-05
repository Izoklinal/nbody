#include "../include/datasets/dataset_damp.hpp"

void DS_Damp::generate(std::vector<Particle> *particles, std::vector<Constraint> *constraints) {
    float resilience = 1;
    float damping = 0.2;
    float radius = 10;

    {
        Particle p1{0};
        p1.pos = { 100, 100 };
        p1.color = RED;
        p1.mass = 1;
        p1.radius = radius;
        p1.apply_force({20, 1});
        particles->push_back(p1);

        Particle p2{0};
        p2.pos = { 200, 100 };
        p2.color = GREEN;
        p2.mass = 3;
        p2.radius = radius;
        particles->push_back(p2);

        Particle p3{0};
        p3.pos = { 100, 200 };
        p3.color = BLUE;
        p3.mass = 2;
        p3.radius = radius;
        particles->push_back(p3);

        Particle p4{0};
        p4.pos = { 200, 200 };
        p4.color = ORANGE;
        p4.mass = 2;
        p4.radius = radius;
        particles->push_back(p4);
    }

    {

        Constraint c1{0};
        c1.a = &(*particles)[0];
        c1.b = &(*particles)[1];
        c1.distance = 100;
        c1.damping = damping;
        c1.resilience = resilience;
        constraints->push_back(c1);
        
        Constraint c2{0};
        c2.a = &(*particles)[1];
        c2.b = &(*particles)[3];
        c2.distance = 100;
        c2.damping = damping;
        c2.resilience = resilience;
        constraints->push_back(c2);
        
        Constraint c3{0};
        c3.a = &(*particles)[3];
        c3.b = &(*particles)[2];
        c3.distance = 100;
        c3.damping = damping;
        c3.resilience = resilience;
        constraints->push_back(c3);
        
        Constraint c4{0};
        c4.a = &(*particles)[2];
        c4.b = &(*particles)[0];
        c4.distance = 100;
        c4.damping = damping;
        c4.resilience = resilience;
        constraints->push_back(c4);
        
        Constraint c5{0};
        c5.a = &(*particles)[0];
        c5.b = &(*particles)[3];
        c5.distance = 141.42;
        c5.damping = damping;
        c5.resilience = resilience;
        constraints->push_back(c5);
        
        Constraint c6{0};
        c6.a = &(*particles)[1];
        c6.b = &(*particles)[2];
        c6.distance = 141.42;
        c6.damping = damping;
        c6.resilience = resilience;
        constraints->push_back(c6);
    }   
}