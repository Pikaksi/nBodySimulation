#pragma once

struct UIState
{
    bool simulationActive = true;
    int simulationSpeed = 30;
    float dt = 1.0f;
    bool renderSimulationParameterUI = true;

    float cameraSpeed = 300.0f;
    float cameraX = 0.0f;
    float cameraY = 0.0f;
    float targetFPS = 60.0f;
    float frameTime = 1.0f / targetFPS;
};

void updateUI(UIState& uiState);
