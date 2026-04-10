#include "raylib.h"
#include <iostream>
#include <cmath>

#include "gravitySystem.hpp"
#include "uiState.hpp"
#include "textureLoader.hpp"

#include <chrono>

void perfGravitySystem()
{
    GravitySystem gravitySystem;
    gravitySystem.init();
    gravitySystem.simulate(10000, 1);
}

void perfGravitySystemNaive()
{
    GravitySystemNaive gravitySystem;
    gravitySystem.init();
    gravitySystem.simulate(2000, 1);
}

int main(void)
{
    //perfGravitySystem(); return 0;
    //perfGravitySystemNaive(); return 0;

    GravitySystem gravitySystem;
    gravitySystem.init();
    /*gravitySystem.print();
    gravitySystem.simulate(1, 1);
    gravitySystem.print();
    return 0;*/

    GravitySystemNaive gravitySystemNaive;
    gravitySystemNaive.init();

    std::cout << "\n\n";

    for (int i = 0; i < 20; i++) {
        auto t1 = std::chrono::high_resolution_clock::now();
        perfGravitySystem();
        auto t2 = std::chrono::high_resolution_clock::now();
        std::cout << "simulation time proper = " << std::chrono::duration_cast<std::chrono::milliseconds>(t2-t1).count() << '\n';

        //t1 = std::chrono::high_resolution_clock::now();
        //gravitySystemNaive.simulate(1000, 1);
        //t2 = std::chrono::high_resolution_clock::now();
        //std::cout << "simulation time naive = " << std::chrono::duration_cast<std::chrono::milliseconds>(t2-t1).count() << '\n';
        //std::cout << std::endl;
    }

    std::cout << "\n\n";
    return 0;

    const int screenWidth = 1920;
    const int screenHeight = 1200;
    const float planetSize = 2;

    SetConfigFlags(FLAG_FULLSCREEN_MODE);
    InitWindow(screenWidth, screenHeight, "Gravity Simulation");

    initTextures();

    UIState uiState;

    SetTargetFPS(uiState.targetFPS);

    while (!WindowShouldClose())
    {
        BeginDrawing();

        ClearBackground(RAYWHITE);

        updateUI(uiState);

        //DrawLineEx((Vector2){ 0, 0 }, (Vector2){ screenWidth, screenHeight }, 2.0f, RED);
        //DrawLineEx((Vector2){ 0, screenHeight }, (Vector2){ screenWidth, 0 }, 2.0f, RED);
        //DrawText("example base code template", 260, 400, 20, LIGHTGRAY);

        /*gravitySystemNaive.simulate(20, 1);
        for (auto& object : gravitySystemNaive.objects) {
            DrawCircle(object.x, object.y, planetSize * cbrt(object.mass), RED);
        }*/
        if (uiState.simulationActive) {
            gravitySystem.simulate(uiState.simulationSpeed, uiState.dt);
        }
        for (int i = 0; i < gravitySystem.objectCount; i++) {
            DrawCircle(gravitySystem.x[i] - uiState.cameraX, gravitySystem.y[i] - uiState.cameraY, planetSize * cbrt(gravitySystem.mass[i]), RED);
        }

        EndDrawing();
    }

    CloseWindow();

    unloadTextures();

    return 0;
}
/*
    WELCOME raylib EXAMPLES CONTRIBUTOR!

    This is a basic template to anyone ready to contribute with some code example for the library,
    here there are some guidelines on how to create an example to be included in raylib

    1. File naming: <module>_<description> - Lower case filename, words separated by underscore,
       no more than 3-4 words in total to describe the example. <module> referes to the primary
       raylib module the example is more related with (code, shapes, textures, models, shaders, raudio)
       i.e: core_input_multitouch, shapes_lines_bezier, shaders_palette_switch

    2. Follow below template structure, example info should list the module, the short description
       and the author of the example, twitter or github info could be also provided for the author
       Short description should also be used on the title of the window

    3. Code should be organized by sections:[Initialization]- [Update] - [Draw] - [De-Initialization]
       Place your code between the dotted lines for every section, please don't mix update logic with drawing
       and remember to unload all loaded resources

    4. Code should follow raylib conventions: https://github.com/raysan5/raylib/wiki/raylib-coding-conventions
       Try to be very organized, using line-breaks appropiately

    5. Add comments to the specific parts of code the example is focus on
       Don't abuse with comments, try to be clear and impersonal on the comments

    6. Try to keep the example simple, under 300 code lines if possible. Try to avoid external dependencies
       Try to avoid defining functions outside the main(). Example should be as self-contained as possible

    7. About external resources, they should be placed in a [resources] folder and those resources
       should be open and free for use and distribution. Avoid propietary content

    8. Try to keep the example simple but with a creative touch
       Simple but beautiful examples are more appealing to users!

    9. In case of additional information is required, just come to raylib Discord channel: example-contributions

    10. Have fun!

    The following files must be updated when adding a new example,
    but it can be automatically done using the raylib provided tool: rexm
    So, no worries if just the .c/.png are provided when adding the example.

     - raylib/examples/<category>/<category>_example_name.c
     - raylib/examples/<category>/<category>_example_name.png
     - raylib/examples/<category>/resources/..
     - raylib/examples/Makefile
     - raylib/examples/Makefile.Web
     - raylib/examples/README.md
     - raylib/projects/VS2022/examples/<category>_example_name.vcxproj
     - raylib/projects/VS2022/raylib.sln
     - raylib.com/common/examples.js
     - raylib.com/examples/<category>/<category>_example_name.html
     - raylib.com/examples/<category>/<category>_example_name.data
     - raylib.com/examples/<category>/<category>_example_name.wasm
     - raylib.com/examples/<category>/<category>_example_name.js
*/

/*******************************************************************************************
*
*   raylib [<module>] example - <name/short description>
*
*   Example complexity rating: [★☆☆☆] 1/4
*
*   Example originally created with raylib 5.5, last time updated with raylib 5.6
*
*   Example contributed by <author_name> (@<user_github>) and reviewed by Ramon Santamaria (@raysan5)
*
*   Example licensed under an unmodified zlib/libpng license, which is an OSI-certified,
*   BSD-like license that allows static linking with closed source software
*
*   Copyright (c) <year_created>-<year_updated> <author_name> (@<user_github>)
*
********************************************************************************************/
