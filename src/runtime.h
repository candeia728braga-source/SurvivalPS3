#pragma once
#include "world.h"
struct RuntimeZombie { float x,y,hp; bool alive; };
struct RuntimeLoot { float x,y; int item; bool available; };
struct RuntimePlayer { float x,y,hp,hunger,thirst; int inventory[5]; };
struct RuntimeGame { WorldMap map; RuntimePlayer player; RuntimeZombie zombies[12]; RuntimeLoot loot[16]; int zombieCount,lootCount,kills; float cooldown; bool gameOver; };
bool runtimeInit(RuntimeGame &g,int width,int height,unsigned seed);
void runtimeFree(RuntimeGame &g);
void runtimeTick(RuntimeGame &g,float dx,float dy,bool attack,bool interact,float dt);
