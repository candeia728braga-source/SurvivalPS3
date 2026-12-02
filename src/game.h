#pragma once
struct Vec2 { float x,y; };
struct Player { Vec2 pos; float health,hunger,thirst; int ammo,food,water; };
struct Zombie { Vec2 pos; float speed; bool active; float hp; };
struct Loot { Vec2 pos; int type; bool active; };
struct Game { Player player; Zombie zombies[16]; Loot loot[12]; int zombieCount,lootCount; bool paused,gameOver; float elapsed; int kills; float attackCooldown; };
void gameInit(Game&g);
void gameUpdate(Game&g,float dx,float dy,bool attack,bool interact,float dt);
void gameUseFood(Game&g);
void gameUseWater(Game&g);
bool gameSave(const Game&g,const char*path);
bool gameLoad(Game&g,const char*path);
