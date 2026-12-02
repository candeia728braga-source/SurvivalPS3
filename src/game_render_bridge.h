#pragma once
#include "game.h"
#include "render/renderer.h"
// Converts live game state to renderer data and camera position.
int gameBuildRenderEntities(const Game &g, RenderEntity *out, int capacity);
RenderHUD gameBuildHUD(const Game &g);
void gameCamera(const Game &g, float &x, float &y);
