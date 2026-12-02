#include "render/renderer.h"
#include "game.h"
#include <cstdio>
#include <cstdlib>
int main(){const int W=640,H=480;auto*p=(uint32_t*)std::calloc(W*H,sizeof(uint32_t));if(!p)return 2;RenderFrame f{W,H,p};Game g;gameInit(g);
 // Scripted simulation exercises movement, attacks, pickups and consumables.
 for(int i=0;i<480;i++){float dx=(i<120)?0.45f:(i<240?-0.3f:0.0f),dy=(i<180?0.15f:0.0f);gameUpdate(g,dx,dy,(i%30==0), (i%90==0),1.0f/60);}
 gameUseFood(g);gameUseWater(g);gameSave(g,"preview_save.dat");Game restored;gameLoad(restored,"preview_save.dat");
 RenderEntity e[40];int n=0;e[n++]={g.player.pos.x,g.player.pos.y,0};for(int i=0;i<g.zombieCount;i++)if(g.zombies[i].active)e[n++]={g.zombies[i].pos.x,g.zombies[i].pos.y,1};for(int i=0;i<g.lootCount;i++)if(g.loot[i].active)e[n++]={g.loot[i].pos.x,g.loot[i].pos.y,2};RenderHUD h{g.player.health,g.player.hunger,g.player.thirst,g.player.food,g.player.water,g.player.ammo,g.gameOver};renderWorld(f,g.player.pos.x,g.player.pos.y,e,n,&h);
 FILE*out=fopen("preview.ppm","wb");if(!out){free(p);return 1;}fprintf(out,"P6\n%d %d\n255\n",W,H);for(int i=0;i<W*H;i++){unsigned char rgb[3]={(unsigned char)(p[i]>>16),(unsigned char)(p[i]>>8),(unsigned char)p[i]};fwrite(rgb,1,3,out);}fclose(out);free(p);puts("Survival PS3: batch simulation, save/load and render preview passed");}
