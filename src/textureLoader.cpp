#include <map>
#include <string>

#include "assertm.hpp"
#include "textureLoader.hpp"
#include "raylib.h"

std::map<TextureID, Texture2D> textureLookup;

void initTextures()
{
    std::map<TextureID, std::string> texturePaths = {
        {TextureID::buttonPlus, "buttonPlus.png"},
        {TextureID::buttonMinus, "buttonMinus.png"}
    };

    std::string vfxPath = "../vfx/";

    for (auto& pair : texturePaths) {
        std::string imagePath = vfxPath + pair.second;
        textureLookup.insert(std::make_pair(pair.first, LoadTexture(imagePath.data())));
    }
}

void unloadTextures()
{
    for (auto& pair : textureLookup) {
        UnloadTexture(pair.second);
    }
}

Texture& getTexture(TextureID textureID)
{
    assertm(textureLookup.count(textureID) == 1, "Requested texture that is not loaded or may not exist.")

    return textureLookup[textureID];
}
