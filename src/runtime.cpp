#include "runtime.h"
#include <cmath>
#include <algorithm>
static float clampf(float v,float a,float b){return v<a?a:v>b?b:v;}
static float distance(float x,float y,float a,float b){float dx=x-a,dy=y-b;return std::sqrt(dx*dx+dy*dy);}
// Runtime coordinates are centered around the map origin; grid coordinates are not.
static int gridX(const WorldMap &m,float x){return (int)std::round(x)+(m.width/2);}
static int gridY(const WorldMap &m,float y){return (int)std::round(y)+(m.height/2);}
static bool blockedAt(const WorldMap &m,float x,float y){return worldBlocked(m,gridX(m,x),gridY(m,y));}
bool runtimeInit(RuntimeGame&g,int w,int h,unsigned seed){if(!worldInit(g.map,w,h))return false;worldGenerate(g.map,seed);g.player={0,0,100,100,100,{0,0,0,0,0}};g.player.inventory[0]=2;g.player.inventory[1]=2;g.zombieCount=8;g.lootCount=10;g.kills=0;g.cooldown=0;g.gameOver=false;float z[][2]={{4,3},{-5,4},{7,-4},{-8,-6},{10,7},{-11,2},{3,-10},{12,10}};for(int i=0;i<g.zombieCount;i++)g.zombies[i]={z[i][0],z[i][1],50,true};float l[][2]={{2,3},{-3,5},{6,6},{-9,0},{3,-7},{11,-4},{-12,8},{8,-11},{-6,-10},{13,0}};for(int i=0;i<g.lootCount;i++)g.loot[i]={l[i][0],l[i][1],i%3,true};return true;}
void runtimeFree(RuntimeGame&g){worldFree(g.map);}
void runtimeTick(RuntimeGame&g,float dx,float dy,bool attack,bool interact,float dt){if(g.gameOver||!g.map.tiles)return;dt=clampf(dt,0,.05f);g.cooldown=std::max(0.f,g.cooldown-dt);auto&p=g.player;float nx=p.x+clampf(dx,-1,1)*3.4f*dt,ny=p.y+clampf(dy,-1,1)*3.4f*dt;if(!blockedAt(g.map,nx,p.y))p.x=nx;if(!blockedAt(g.map,p.x,ny))p.y=ny;p.hunger=clampf(p.hunger-.012f*dt,0,100);p.thirst=clampf(p.thirst-.02f*dt,0,100);if(p.hunger<15)p.hp-=.1f*dt;if(p.thirst<15)p.hp-=.15f*dt;
if(attack&&g.cooldown<=0){g.cooldown=.4f;int target=-1;float best=1.35f;for(int i=0;i<g.zombieCount;i++)if(g.zombies[i].alive){float d=distance(p.x,p.y,g.zombies[i].x,g.zombies[i].y);if(d<best){best=d;target=i;}}if(target>=0){g.zombies[target].hp-=30;if(g.zombies[target].hp<=0){g.zombies[target].alive=false;g.kills++;}}}
for(int i=0;i<g.zombieCount;i++){auto&z=g.zombies[i];if(!z.alive)continue;float d=distance(p.x,p.y,z.x,z.y);if(d>.5f){float step=1.0f*dt;float vx=(p.x-z.x)/d*step,vy=(p.y-z.y)/d*step;if(!blockedAt(g.map,z.x+vx,z.y))z.x+=vx;if(!blockedAt(g.map,z.x,z.y+vy))z.y+=vy;}if(distance(p.x,p.y,z.x,z.y)<.7f)p.hp-=10*dt;}
if(interact){for(int i=0;i<g.lootCount;i++){auto&l=g.loot[i];if(!l.available||distance(p.x,p.y,l.x,l.y)>1.3f)continue;l.available=false;if(l.item>=0&&l.item<5)p.inventory[l.item]++;break;}}
p.hp=clampf(p.hp,0,100);if(p.hp<=0)g.gameOver=true;}
