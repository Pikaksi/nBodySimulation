#pragma once

#include <raylib.h>
#include <string>

#include "textureLoader.hpp"

struct ButtonData
{
    Vector2 pos;
    Vector2 size;
    Texture2D& texture;

    ButtonData(Vector2 pos, Vector2 size, TextureID buttonTextureID)
        : pos(pos), size(size), texture(getTexture(buttonTextureID))
    {}
};

void renderButton(ButtonData& buttonData);
bool pressedButton(ButtonData& buttonData);
