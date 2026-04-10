#include <raylib.h>
#include <string>
#include <iostream>

#include "uiState.hpp"
#include "button.hpp"
#include "textureLoader.hpp"

void renderSimulationParameterUI(UIState& uiState)
{
    int rowHeight = 40;
    int fontSize = 30;
    int leftMargin = 50;
    int upMargin = 50;
    int currentRow = 0;
    int doubleButtonGap = 10;

    float defaultChangeMultiplier = 
        (IsKeyDown(KEY_LEFT_CONTROL) ? 100 : 1) *
        (IsKeyDown(KEY_LEFT_SHIFT) ? 10 : 1);

    {
        std::string text = "Location: " + std::to_string(uiState.cameraX) + " " + std::to_string(uiState.cameraY);
        DrawText(text.data(), 
                 leftMargin,
                 upMargin + rowHeight * currentRow,
                 fontSize, BLUE);

        currentRow += 1;
    }

    {
        Vector2 buttonSize = Vector2{(float)fontSize * 2 + doubleButtonGap, (float)fontSize};

        Vector2 minusLoc = Vector2{(float)leftMargin, (float)upMargin + currentRow * rowHeight};
        ButtonData minusButton = ButtonData(minusLoc, buttonSize, TextureID::buttonMinus);
        renderButton(minusButton);

        if (pressedButton(minusButton)) uiState.simulationActive = !uiState.simulationActive;

        std::string text = "Simulation active: " + std::to_string(uiState.simulationActive);
        DrawText(text.data(), 
                 leftMargin + buttonSize.x + doubleButtonGap,
                 upMargin + rowHeight * currentRow,
                 fontSize, BLUE);

        currentRow += 1;
    }

    {
        Vector2 buttonSize = Vector2{(float)fontSize, (float)fontSize};

        Vector2 minusLoc = Vector2{(float)leftMargin, (float)upMargin + currentRow * rowHeight};
        ButtonData minusButton = ButtonData(minusLoc, buttonSize, TextureID::buttonMinus);
        renderButton(minusButton);

        Vector2 plusLoc = Vector2{(float)leftMargin + buttonSize.x + doubleButtonGap,
                                  (float)upMargin + currentRow * rowHeight};
        ButtonData plusButton = ButtonData(plusLoc, buttonSize, TextureID::buttonPlus);
        renderButton(plusButton);

        if (pressedButton(minusButton)) uiState.simulationSpeed -= defaultChangeMultiplier;
        if (pressedButton(plusButton)) uiState.simulationSpeed += defaultChangeMultiplier;

        std::string text = "Simulation speed: " + std::to_string(uiState.simulationSpeed);
        DrawText(text.data(), 
                 leftMargin + buttonSize.x * 2 + doubleButtonGap * 2,
                 upMargin + rowHeight * currentRow,
                 fontSize, BLUE);

        currentRow += 1;
    }

    {
        Vector2 buttonSize = Vector2{(float)fontSize, (float)fontSize};

        Vector2 minusLoc = Vector2{(float)leftMargin, (float)upMargin + currentRow * rowHeight};
        ButtonData minusButton = ButtonData(minusLoc, buttonSize, TextureID::buttonMinus);
        renderButton(minusButton);

        Vector2 plusLoc = Vector2{(float)leftMargin + buttonSize.x + doubleButtonGap,
                                  (float)upMargin + currentRow * rowHeight};
        ButtonData plusButton = ButtonData(plusLoc, buttonSize, TextureID::buttonPlus);
        renderButton(plusButton);

        if (pressedButton(minusButton)) uiState.dt -= 0.1f * defaultChangeMultiplier;
        if (pressedButton(plusButton)) uiState.dt += 0.1f * defaultChangeMultiplier;

        std::string text = "Time step: " + std::to_string(uiState.dt);
        DrawText(text.data(), 
                 leftMargin + buttonSize.x * 2 + doubleButtonGap * 2,
                 upMargin + rowHeight * currentRow,
                 fontSize, BLUE);

        currentRow += 1;
    }

    uiState.simulationSpeed = std::max(0, uiState.simulationSpeed);
    uiState.dt = std::max(0.0f, uiState.dt);

    /*std::string locationText = 
        + "Location: " + std::to_string(uiState.cameraX) + " " + std::to_string(uiState.cameraY) + "\n"
        + "Simulation speed: " + std::to_string(uiState.simulationSpeed) + "\n"
        + "Time step: " + std::to_string(uiState.dt);
    DrawText(locationText.data(), 50, 50, 30, BLUE);

    if (IsKeyPressed(KEY_SPACE)) {
        uiState.simulationActive = !uiState.simulationActive;
    }
    ButtonData testButton = ButtonData(Vector2{300, 300}, Vector2{100, 100}, TextureID::buttonPlus);
    renderButton(testButton);
    if (pressedButton(testButton)) {
        std::string testButtonText = "hello test";
        DrawText(testButtonText.data(), 500, 500, 30, BLUE);
    }*/
}

void updateUI(UIState& uiState)
{
    if (IsKeyPressed(KEY_F1)) {
        uiState.renderSimulationParameterUI = !uiState.renderSimulationParameterUI;
    }

    if (uiState.renderSimulationParameterUI) {
        renderSimulationParameterUI(uiState);
    }

    if (IsKeyPressed(KEY_SPACE)) {
        uiState.simulationActive = !uiState.simulationActive;
    }

    // Positive y is down.
    if (IsKeyDown(KEY_W)) uiState.cameraY -= uiState.cameraSpeed * uiState.frameTime;
    if (IsKeyDown(KEY_S)) uiState.cameraY += uiState.cameraSpeed * uiState.frameTime;
    if (IsKeyDown(KEY_D)) uiState.cameraX += uiState.cameraSpeed * uiState.frameTime;
    if (IsKeyDown(KEY_A)) uiState.cameraX -= uiState.cameraSpeed * uiState.frameTime;

}

