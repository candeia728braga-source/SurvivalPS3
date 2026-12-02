#include "game_render_bridge.h"
#include <algorithm>
int gameBuildRenderEntities(const Game &g, RenderEntity *out, int capacity){
 int n=0; if(!out||capacity<=0)return 0;
 if(n<capacity)out[n++]={g.player.pos.x,g.player.pos.y,0};
 for(int i=0;i<g.zombieCount&&n<capacity;i++)if(g.zombies[i].active)out[n++]={g.zombies[i].pos.x,g.zombies[i].pos.y,1};
 for(int i=0;i<g.lootCount&&n<capacity;i++)if(g.loot[i].active)out[n++]={g.loot[i].pos.x,g.loot[i].pos.y,2};
 return n;
}
RenderHUD gameBuildHUD(const Game &g){RenderHUD h={g.player.health,g.player.hunger,g.player.thirst,g.player.food,g.player.water,g.player.ammo,g.gameOver};return h;}
void gameCamera(const Game &g,float &x,float &y){x=g.player.pos.x;y=g.player.pos.y;}
