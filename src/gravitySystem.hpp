#pragma once

#include <cstdlib>
#include <vector>

struct GravityObject
{
    float mass;
    float x, y;
    float velX, velY;

    GravityObject(float mass, float x, float y, float velX, float velY)
        : mass(mass), x(x), y(y), velX(velX), velY(velY) {}
};

struct GravitySystemNaive
{
    float gravitationalConstant;
    std::vector<GravityObject> objects;

    void print();
    void init();
    void simulate(int timeSteps, float dt);
};

struct GravitySystem
{
    float gravitationalConstant;
    int objectCount;
    std::vector<float> x, y, velX, velY, mass;

    void print();
    void init();
    void simulate(int timeSteps, float dt);
};
