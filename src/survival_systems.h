#pragma once
// Consolidated survival gameplay systems: inventory, doors, interior state and melee.
struct ItemStack { int id; int quantity; };
struct HouseDoor { float x,y; bool open; bool locked; };
struct SurvivorState { int inventory[8]; int weaponDurability; int barricadeBoards; bool indoors; int currentHouse; };
struct HouseState { bool visited; int loot[4]; };
void systemsInit(SurvivorState &s,HouseState houses[4],HouseDoor doors[4]);
bool systemsInteractDoor(SurvivorState &s,HouseDoor doors[4],float px,float py);
bool systemsLootHouse(SurvivorState &s,HouseState &h,int itemSlot);
bool systemsMelee(SurvivorState &s,int &zombieHP,float distance);
bool systemsBarricade(SurvivorState &s,HouseDoor &door);
