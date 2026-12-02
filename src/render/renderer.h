#pragma once
#include <cstdint>
struct RenderFrame { int width,height; uint32_t *pixels; };
struct RenderEntity { float x,y; int kind; }; // 0 player, 1 zombie, 2 loot
struct RenderHUD { float health,hunger,thirst; int food,water,ammo; bool gameOver; };
void renderWorld(RenderFrame &f, float cameraX,float cameraY,const RenderEntity *entities,int count,const RenderHUD* hud=0);
