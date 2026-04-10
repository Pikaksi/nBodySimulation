#include "button.hpp"
#include "raylib.h"
#include <iostream>

void renderButton(ButtonData& buttonData)
{
    Rectangle fromRec = {0, 0, (float)buttonData.texture.width, (float)buttonData.texture.height};
    Rectangle toRec = {buttonData.pos.x,
                       buttonData.pos.y,
                       buttonData.size.x,
                       buttonData.size.y};
    //DrawTextureRec(buttonData.texture, rec, buttonData.pos, WHITE);
    DrawTexturePro(buttonData.texture, fromRec, toRec, {0, 0}, 0, WHITE);
}

bool pressedButton(ButtonData& buttonData)
{
    if (!IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) { return false; }
    Vector2 pos = GetMousePosition();

    return buttonData.pos.x <= pos.x && pos.x <= buttonData.pos.x + buttonData.size.x &&
           buttonData.pos.y <= pos.y && pos.y <= buttonData.pos.y + buttonData.size.y;
}
