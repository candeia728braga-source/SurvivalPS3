#include "game.h"
#include <cmath>
#include <algorithm>
#include <cstdio>
static float clamp(float v,float a,float b){return v<a?a:v>b?b:v;}
static float dist(Vec2 a,Vec2 b){float x=a.x-b.x,y=a.y-b.y;return std::sqrt(x*x+y*y);}
static bool blocked(float x,float y){if(x<-15||x>15||y<-15||y>15)return true;for(int by=-10;by<=10;by+=5)for(int bx=-10;bx<=10;bx+=5)if(std::abs(bx)>2&&std::abs(by)>2&&std::abs(x-bx)<1.15f&&std::abs(y-by)<1.15f)return true;return false;}
void gameInit(Game&g){g.player={{0,0},100,100,100,4,2,2};g.zombieCount=9;g.lootCount=10;g.paused=false;g.gameOver=false;g.elapsed=0;g.kills=0;g.attackCooldown=0;
 Vec2 z[]={{5,3},{-4,6},{8,-2},{-7,-5},{11,7},{-10,2},{4,-9},{-12,-11},{13,11}};for(int i=0;i<g.zombieCount;i++)g.zombies[i]={z[i],0.68f+(i%3)*.13f,true,40};
 Vec2 l[]={{3,2},{-3,4},{7,5},{-8,0},{2,-7},{12,-4},{-12,8},{9,-12},{-6,-11},{14,0}};for(int i=0;i<g.lootCount;i++)g.loot[i]={l[i],i%3,true};}
void gameUseFood(Game&g){if(g.player.food>0&&g.player.hunger<100&&!g.gameOver){g.player.food--;g.player.hunger=clamp(g.player.hunger+38,0,100);}}
void gameUseWater(Game&g){if(g.player.water>0&&g.player.thirst<100&&!g.gameOver){g.player.water--;g.player.thirst=clamp(g.player.thirst+42,0,100);}}
void gameUpdate(Game&g,float dx,float dy,bool attack,bool interact,float dt){if(g.paused||g.gameOver)return;dt=clamp(dt,0,.05f);g.elapsed+=dt;g.attackCooldown=std::max(0.f,g.attackCooldown-dt);Player&p=g.player;
 float nx=p.pos.x+clamp(dx,-1,1)*3.2f*dt,ny=p.pos.y+clamp(dy,-1,1)*3.2f*dt;if(!blocked(nx,p.pos.y))p.pos.x=nx;if(!blocked(p.pos.x,ny))p.pos.y=ny;
 p.hunger=clamp(p.hunger-.012f*dt,0,100);p.thirst=clamp(p.thirst-.02f*dt,0,100);if(p.hunger<20)p.health=clamp(p.health-.06f*dt,0,100);if(p.thirst<20)p.health=clamp(p.health-.09f*dt,0,100);
 if(attack&&g.attackCooldown<=0){g.attackCooldown=.42f;int target=-1;float nearest=1.25f;for(int i=0;i<g.zombieCount;i++){Zombie&z=g.zombies[i];float d=dist(p.pos,z.pos);if(z.active&&d<nearest){nearest=d;target=i;}}if(target>=0){Zombie&z=g.zombies[target];z.hp-=28;if(z.hp<=0){z.active=false;g.kills++;}}}
 for(int i=0;i<g.zombieCount;i++){Zombie&z=g.zombies[i];if(!z.active)continue;float d=dist(p.pos,z.pos);if(d>0.55f){float step=z.speed*dt,vx=(p.pos.x-z.pos.x)/d*step,vy=(p.pos.y-z.pos.y)/d*step;if(!blocked(z.pos.x+vx,z.pos.y))z.pos.x+=vx;if(!blocked(z.pos.x,z.pos.y+vy))z.pos.y+=vy;}if(dist(p.pos,z.pos)<.65f)p.health=clamp(p.health-12*dt,0,100);}
 if(interact){for(int i=0;i<g.lootCount;i++){Loot&l=g.loot[i];if(!l.active||dist(p.pos,l.pos)>1.25f)continue;l.active=false;if(l.type==0)p.food++;else if(l.type==1)p.water++;else p.ammo++;break;}}
 if(p.health<=0)g.gameOver=true;}
bool gameSave(const Game&g,const char*path){FILE*f=fopen(path,"wb");if(!f)return false;bool ok=fwrite(&g,sizeof(Game),1,f)==1;fclose(f);return ok;}
bool gameLoad(Game&g,const char*path){FILE*f=fopen(path,"rb");if(!f)return false;Game tmp;bool ok=fread(&tmp,sizeof(Game),1,f)==1;fclose(f);if(ok&&tmp.zombieCount>=0&&tmp.zombieCount<=16&&tmp.lootCount>=0&&tmp.lootCount<=12)g=tmp;else ok=false;return ok;}
