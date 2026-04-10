#include <memory>
#include <cmath>
#include <vector>
#include <iostream>
#include <immintrin.h>
#include <thread>

#include "simulateVectorized.hpp"


// beginIndex is inclusive
// endIndex is exclusive
void simulateThreadVectorized(GravitySystem& gravitySystem, int beginIndex, int endIndex, int timeSteps, float dt)
{
    auto& x = gravitySystem.x;
    auto& y = gravitySystem.y;
    auto& velX = gravitySystem.velX;
    auto& velY = gravitySystem.velY;
    auto& mass = gravitySystem.mass;
    int objectCount = gravitySystem.objectCount;

    auto nSquarendTemp1 = std::make_unique<float[]>(objectCount);
    auto nSquarendTemp2 = std::make_unique<float[]>(objectCount);

    __mmask16 masks16[17];
    for (int i = 0; i < 17; i++) {
        int mask = 0;
        for (int k = 0; k < i; k++) {
            mask |= (1 << k);
        }
        masks16[i] = _mm512_int2mask(mask);
    }
    __mmask16 fullMask16 = masks16[16];

    /*float testIn[16];
    float testOut[16];
    for (int i = 0; i < 16; i++) {
        testIn[i] = i;
    }

    __m512 test1 = _mm512_maskz_expandloadu_ps(testMask, testIn);
    __m512 test2 = _mm512_maskz_expandloadu_ps(testMask, testIn);
    __m512 test3 = _mm512_add_ps(test1, test2);
    _mm512_mask_compressstoreu_ps(testOut, testMask, test3);

    for (int i = 0; i < 16; i++) {
        std::cout << testOut[i] << "\n";
    }
    return;*/

    alignas(64) float tempData[16];

    float full10Array[16];
    for (int i = 0; i < 16; i++) {
        full10Array[i] = 10.0f;
    }
    __m512 full10Vec = _mm512_load_ps(full10Array);


    for (int time = 0; time < timeSteps; time++) {

        for (int i = 0; i < objectCount; i++) {
            float xi = x[i];
            for (int i = 0; i < 16; i++) tempData[i] = xi;
            __m512 xiVec = _mm512_loadu_ps(tempData);

            float yi = y[i];
            for (int i = 0; i < 16; i++) tempData[i] = yi;
            __m512 yiVec = _mm512_loadu_ps(tempData);

            __m512 resultXVec = _mm512_set1_ps(0);
            __m512 resultYVec = _mm512_set1_ps(0);

            for (int k = 0; k < objectCount; k += 16) {

                unsigned int remaining = std::min(16, objectCount - k);
                __mmask16 mask = masks16[remaining];

                __m512 xkVec = _mm512_maskz_expandloadu_ps(mask, x.data() + k);
                __m512 dstXVec = _mm512_sub_ps(xkVec, xiVec);
                __m512 dstXSquaredVec = _mm512_mul_ps(dstXVec, dstXVec);

                __m512 ykVec = _mm512_maskz_expandloadu_ps(mask, y.data() + k);
                __m512 dstYVec = _mm512_sub_ps(ykVec, yiVec);
                __m512 dstYSquaredVec = _mm512_mul_ps(dstYVec, dstYVec);

                __m512 dstXPlusYSquaredVec = _mm512_add_ps(dstXSquaredVec, dstYSquaredVec);
                __m512 dstVec = _mm512_sqrt_ps(dstXPlusYSquaredVec);

                // dst <= 10 check
                __mmask16 lt10Mask = _mm512_cmp_ps_mask(dstVec, full10Vec, _CMP_LE_OS);
                dstVec = _mm512_mask_load_ps(dstVec, lt10Mask, full10Array);

                __m512 dst2Vec = _mm512_mul_ps(dstVec, dstVec);
                __m512 dst3Vec = _mm512_mul_ps(dst2Vec, dstVec);

                __m512 massVec = _mm512_maskz_expandloadu_ps(mask, mass.data() + k);
                __m512 massDstVec = _mm512_div_ps(massVec, dst3Vec);

                __m512 accelXVec = _mm512_mul_ps(dstXVec, massDstVec);
                resultXVec = _mm512_add_ps(resultXVec, accelXVec);

                __m512 accelYVec = _mm512_mul_ps(dstYVec, massDstVec);
                resultYVec = _mm512_add_ps(resultYVec, accelYVec);
            }

            float accelerationX = _mm512_reduce_add_ps(resultXVec);

            _mm512_mask_compressstoreu_ps(tempData, fullMask16, resultYVec);
            float accelerationY = 0;
            for (int i = 0; i < 16; i++) {
                accelerationY += tempData[i];
            }

            gravitySystem.velX[i] += dt * accelerationX * gravitySystem.gravitationalConstant;
            gravitySystem.velY[i] += dt * accelerationY * gravitySystem.gravitationalConstant;
        }

        for (int i = 0; i < objectCount; i++) {

            gravitySystem.x[i] += dt * gravitySystem.velX[i];
            gravitySystem.y[i] += dt * gravitySystem.velY[i];
        }
    }
}

/*void simulateVectorized3(GravitySystem &gravitySystem, int timeSteps, float dt)
{
    int threadCount = 4;

    std::vector<std::thread> threads;
    for (int i = 0; i < threadCount; i++) {
        std::thread newThread(simulateThreadVectorized, gravitySystem, timeSteps, dt);
        threads.push_back(newThread);
    }

    for (int i = 0; i < threadCount; i++) {
        threads[i].join();
    }
    return;
}
*/
// ---- old versions ----


void simulateVectorized(GravitySystem& gravitySystem, int timeSteps, float dt)
{
    auto& x = gravitySystem.x;
    auto& y = gravitySystem.y;
    auto& velX = gravitySystem.velX;
    auto& velY = gravitySystem.velY;
    auto& mass = gravitySystem.mass;
    int objectCount = gravitySystem.objectCount;

    auto nSquarendTemp1 = std::make_unique<float[]>(objectCount);
    auto nSquarendTemp2 = std::make_unique<float[]>(objectCount);

    __mmask16 masks16[17];
    for (int i = 0; i < 17; i++) {
        int mask = 0;
        for (int k = 0; k < i; k++) {
            mask |= (1 << k);
        }
        masks16[i] = _mm512_int2mask(mask);
    }
    __mmask16 fullMask16 = masks16[16];

    /*float testIn[16];
    float testOut[16];
    for (int i = 0; i < 16; i++) {
        testIn[i] = i;
    }

    __m512 test1 = _mm512_maskz_expandloadu_ps(testMask, testIn);
    __m512 test2 = _mm512_maskz_expandloadu_ps(testMask, testIn);
    __m512 test3 = _mm512_add_ps(test1, test2);
    _mm512_mask_compressstoreu_ps(testOut, testMask, test3);

    for (int i = 0; i < 16; i++) {
        std::cout << testOut[i] << "\n";
    }
    return;*/

    alignas(64) float tempData[16];

    float full10Array[16];
    for (int i = 0; i < 16; i++) {
        full10Array[i] = 10.0f;
    }
    __m512 full10Vec = _mm512_load_ps(full10Array);


    for (int time = 0; time < timeSteps; time++) {

        for (int i = 0; i < objectCount; i++) {
            float xi = x[i];
            for (int i = 0; i < 16; i++) tempData[i] = xi;
            __m512 xiVec = _mm512_loadu_ps(tempData);

            float yi = y[i];
            for (int i = 0; i < 16; i++) tempData[i] = yi;
            __m512 yiVec = _mm512_loadu_ps(tempData);

            __m512 resultXVec = _mm512_set1_ps(0);
            __m512 resultYVec = _mm512_set1_ps(0);

            for (int k = 0; k < objectCount; k += 16) {

                unsigned int remaining = std::min(16, objectCount - k);
                __mmask16 mask = masks16[remaining];

                __m512 xkVec = _mm512_maskz_expandloadu_ps(mask, x.data() + k);
                __m512 dstXVec = _mm512_sub_ps(xkVec, xiVec);
                __m512 dstXSquaredVec = _mm512_mul_ps(dstXVec, dstXVec);

                __m512 ykVec = _mm512_maskz_expandloadu_ps(mask, y.data() + k);
                __m512 dstYVec = _mm512_sub_ps(ykVec, yiVec);
                __m512 dstYSquaredVec = _mm512_mul_ps(dstYVec, dstYVec);

                __m512 dstXPlusYSquaredVec = _mm512_add_ps(dstXSquaredVec, dstYSquaredVec);
                __m512 dstVec = _mm512_sqrt_ps(dstXPlusYSquaredVec);

                // dst <= 10 check
                dstVec = _mm512_max_ps(dstVec, full10Vec);

                __m512 dst2Vec = _mm512_mul_ps(dstVec, dstVec);
                __m512 dst3Vec = _mm512_mul_ps(dst2Vec, dstVec);

                __m512 massVec = _mm512_maskz_expandloadu_ps(mask, mass.data() + k);
                __m512 massDstVec = _mm512_div_ps(massVec, dst3Vec);

                __m512 accelXVec = _mm512_mul_ps(dstXVec, massDstVec);
                resultXVec = _mm512_add_ps(resultXVec, accelXVec);

                __m512 accelYVec = _mm512_mul_ps(dstYVec, massDstVec);
                resultYVec = _mm512_add_ps(resultYVec, accelYVec);
            }

            float accelerationX = _mm512_reduce_add_ps(resultXVec);

            float accelerationY = _mm512_reduce_add_ps(resultYVec);

            gravitySystem.velX[i] += dt * accelerationX * gravitySystem.gravitationalConstant;
            gravitySystem.velY[i] += dt * accelerationY * gravitySystem.gravitationalConstant;
        }

        for (int i = 0; i < objectCount; i++) {

            gravitySystem.x[i] += dt * gravitySystem.velX[i];
            gravitySystem.y[i] += dt * gravitySystem.velY[i];
        }
    }
}

void simulateVectorized2(GravitySystem& gravitySystem, int timeSteps, float dt)
{
    auto& x = gravitySystem.x;
    auto& y = gravitySystem.y;
    auto& velX = gravitySystem.velX;
    auto& velY = gravitySystem.velY;
    auto& mass = gravitySystem.mass;
    int objectCount = gravitySystem.objectCount;

    for (int time = 0; time < timeSteps; time++) {

        for (int i = 0; i < objectCount; i++) {
            float xi = x[i];
            float yi = y[i];
            float accelerationX = 0;
            float accelerationY = 0;

            for (int k = 0; k < objectCount; k++) {
                if (k == i) continue;

                float dstx = x[k] - xi;
                float dsty = y[k] - yi;
                float dst = sqrt(dstx * dstx + dsty * dsty);

                if (dst <= 10) dst = 10;

                float temp = mass[k] / (dst * dst * dst);

                accelerationX += dstx * temp;
                accelerationY += dsty * temp;
            }

            gravitySystem.velX[i] += dt * accelerationX * gravitySystem.gravitationalConstant;
            gravitySystem.velY[i] += dt * accelerationY * gravitySystem.gravitationalConstant;
        }

        for (int i = 0; i < objectCount; i++) {

            gravitySystem.x[i] += dt * gravitySystem.velX[i];
            gravitySystem.y[i] += dt * gravitySystem.velY[i];
        }
    }
}
