#pragma once
// World grid for Survival PS3. Coordinates are world-space tiles.
// Tile types: 0 grass, 1 road, 2 wall, 3 door, 4 window, 5 floor, 6 loot.
struct WorldTile { unsigned char type; unsigned char variant; };
struct WorldMap { int width,height; WorldTile *tiles; };
int worldInit(WorldMap &map,int width,int height);
void worldFree(WorldMap &map);
WorldTile worldGet(const WorldMap &map,int x,int y);
void worldSet(WorldMap &map,int x,int y,unsigned char type,unsigned char variant=0);
bool worldBlocked(const WorldMap &map,int x,int y);
void worldGenerate(WorldMap &map,unsigned int seed);
