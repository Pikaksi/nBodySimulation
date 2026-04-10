#include <iostream>
#include <cmath>

#include "gravitySystem.hpp"
#include "simulateNaive.hpp"
#include "simulateVectorized.hpp"

void GravitySystemNaive::print()
{
    std::cout << "\n---------------------------------\n";
    std::cout << this->gravitationalConstant << "\n" << "\n";

    auto& objects = this->objects;
    for (int i = 0; i < objects.size(); i++) {
        std::cout << "pos = " << objects[i].x << " " << objects[i].y << " | vel = " 
            << objects[i].velX << " " << objects[i].velY << " | mass = " << objects[i].mass << "\n";
    }
    std::cout << std::endl;
}

float randomFloat(float a, float b)
{
    return static_cast<float>(rand()) / (static_cast<float>(RAND_MAX) / (b - a)) + a;
}

void curlSpeed(float centerX, float centerY, GravityObject& gravityObject, float multiplier)
{
    float dstX = gravityObject.x - centerX;
    float dstY = gravityObject.y - centerY;
    float speedX = dstY;
    float speedY = -dstX;

    float speed = sqrt(speedX * speedX + speedY * speedY);

    float mult2 = sqrt(multiplier / (speed * speed * speed));

    gravityObject.velX += speedX * mult2;
    gravityObject.velY += speedY * mult2;
}

void curlSpeedValues(float centerX, float centerY, float x, float y, float& velX, float& velY, float multiplier)
{
    float dstX = x - centerX;
    float dstY = y - centerY;
    float speedX = dstY;
    float speedY = -dstX;

    float speed = sqrt(speedX * speedX + speedY * speedY);

    float mult2 = sqrt(multiplier / (speed * speed * speed));

    velX += speedX * mult2;
    velY += speedY * mult2;
}

void GravitySystemNaive::init()
{
    auto& gravitySystem = *this;
    gravitySystem.gravitationalConstant = 0.0001f;
    
    gravitySystem.objects.clear();
    /* 
    gravitySystem.objects.push_back(GravityObject(3, 500, 500, 0, 0));
    gravitySystem.objects.push_back(GravityObject(2, 700, 500, 0, 0));
    gravitySystem.objects.push_back(GravityObject(1, 600, 600, 0, 0));
    */

    float sunX = 900;
    float sunY = 500;
    float sunMass = 10000;
    gravitySystem.objects.push_back(GravityObject(sunMass, sunX, sunY, 0, 0));

    for (int i = 0; i < 500; i++) {
        gravitySystem.objects.push_back(GravityObject(
            randomFloat(1, 10),
            randomFloat(200, 1600),
            randomFloat(200, 800),
            randomFloat(0, 0),
            randomFloat(0, 0)
        ));
        curlSpeed(sunX, sunY, gravitySystem.objects.back(), sunMass * gravitySystem.gravitationalConstant);
    }
}

void GravitySystemNaive::simulate(int timeSteps, float dt)
{
    simulateGravityNaive(*this, timeSteps, dt);
}

void GravitySystem::init()
{
    auto& gravitySystem = *this;
    gravitySystem.gravitationalConstant = 0.0001f;
    
    gravitySystem.x.clear();
    gravitySystem.y.clear();
    gravitySystem.velX.clear();
    gravitySystem.velY.clear();
    gravitySystem.mass.clear();
    /* 
    gravitySystem.objects.push_back(GravityObject(3, 500, 500, 0, 0));
    gravitySystem.objects.push_back(GravityObject(2, 700, 500, 0, 0));
    gravitySystem.objects.push_back(GravityObject(1, 600, 600, 0, 0));
    */
    const int screenWidth = 1920;
    const int screenHeight = 1200;

    float sunX = screenWidth / 2;
    float sunY = screenHeight / 2;
    float sunMass = 1000;
    gravitySystem.mass.push_back(sunMass);
    gravitySystem.x.push_back(sunX);
    gravitySystem.y.push_back(sunY);
    gravitySystem.velX.push_back(0);
    gravitySystem.velY.push_back(0);

    float planetMasses = 0;
    int planetCount = 400;
    for (int i = 0; i < planetCount; i++) {
        gravitySystem.x.push_back(randomFloat(100, screenWidth - 100));
        gravitySystem.y.push_back(randomFloat(100, screenHeight - 100));
        gravitySystem.velX.push_back(randomFloat(0, 0));
        gravitySystem.velY.push_back(randomFloat(0, 0));
        gravitySystem.mass.push_back(randomFloat(1, 10));
        planetMasses += mass.back();
    }

    for (int i = 1; i <= planetCount; i++) {
        
        curlSpeedValues(sunX, sunY, 
                        gravitySystem.x[i], gravitySystem.y[i], 
                        gravitySystem.velX[i], gravitySystem.velY[i], 
                        sunMass * gravitySystem.gravitationalConstant);
    }
    gravitySystem.objectCount = gravitySystem.mass.size();
}

void GravitySystem::print()
{
    std::cout << "\n---------------------------------\n";
    std::cout << this->gravitationalConstant << "\n" << "\n";

    for (int i = 0; i < this->objectCount; i++) {
        std::cout << "pos = " << this->x[i] << " " << this->y[i] << " | vel = " 
            << this->velX[i] << " " << this->velY[i] << " | mass = " << this->mass[i] << "\n";
    }
    std::cout << std::endl;
}

void GravitySystem::simulate(int timeSteps, float dt)
{
    simulateVectorized(*this, timeSteps, dt);
}

