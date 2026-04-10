#pragma once

#include <raylib.h>

enum class TextureID : int
{
    buttonPlus,
    buttonMinus
};

void initTextures();
void unloadTextures();
Texture& getTexture(TextureID textureID);


