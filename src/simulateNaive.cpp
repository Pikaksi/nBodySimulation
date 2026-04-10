#include "simulateNaive.hpp"
#include <array>
#include <memory>
#include <cmath>
#include <vector>

void simulateGravityNaive(GravitySystemNaive& gravitySystem, int timeSteps, float dt)
{
    for (int step = 0; step < timeSteps; step++) {
        std::vector<GravityObject>& objects = gravitySystem.objects;

        auto accelerationX = std::make_unique<float[]>(objects.size());
        auto accelerationY = std::make_unique<float[]>(objects.size());

        for (int i = 0; i < objects.size(); i++) {
            float accelerationX = 0;
            float accelerationY = 0;

            for (int k = 0; k < objects.size(); k++) {
                if (k == i) continue;

                float dstx = objects[k].x - objects[i].x;
                float dsty = objects[k].y - objects[i].y;
                float dst = sqrt(dstx * dstx + dsty * dsty);

                if (dst <= 10) dst = 10;

                float temp = objects[k].mass / (dst * dst * dst);

                accelerationX += dstx * temp;
                accelerationY += dsty * temp;
            }
            accelerationX *= gravitySystem.gravitationalConstant;
            accelerationY *= gravitySystem.gravitationalConstant;

            objects[i].velX += dt * accelerationX;
            objects[i].velY += dt * accelerationY;
        }

        for (int i = 0; i < objects.size(); i++) {
            objects[i].x += dt * objects[i].velX;
            objects[i].y += dt * objects[i].velY;
        }
    }
}
