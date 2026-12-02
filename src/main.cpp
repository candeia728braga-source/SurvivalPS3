#include "runtime.h"
#include "render/renderer.h"
#include "platform/rsx_framebuffer.h"
#include <cstdio>
#include <cstdlib>
#ifdef __PS3__
#include <sys/process.h>
#include <sysutil/sysutil.h>
#include "platform/ps3_input.h"
static volatile bool running=true;
static void sysCallback(u64 status,u64 param){(void)param;if(status==SYSUTIL_EXIT_GAME)running=false;}
static int renderRuntime(RuntimeGame &g, RenderFrame &frame){
    RenderEntity entities[29]; int n=0;
    entities[n++]={g.player.x,g.player.y,0};
    for(int i=0;i<g.zombieCount&&n<29;i++) if(g.zombies[i].alive) entities[n++]={g.zombies[i].x,g.zombies[i].y,1};
    for(int i=0;i<g.lootCount&&n<29;i++) if(g.loot[i].available) entities[n++]={g.loot[i].x,g.loot[i].y,2};
    RenderHUD hud={g.player.hp,g.player.hunger,g.player.thirst,g.player.inventory[0],g.player.inventory[1],g.player.inventory[2],g.gameOver};
    renderWorld(frame,g.player.x,g.player.y,entities,n,&hud); return n;
}
int main(){
    sysUtilRegisterCallback(0,sysCallback,0);
    if(!ps3InputInit()) return 1;
    RuntimeGame g;if(!runtimeInit(g,64,64,0x5A17u))return 2;
    RenderFrame frame={SURVIVAL_FB_WIDTH,SURVIVAL_FB_HEIGHT,(uint32_t*)malloc(SURVIVAL_FB_WIDTH*SURVIVAL_FB_HEIGHT*sizeof(uint32_t))};
    if(!frame.pixels){runtimeFree(g);return 3;}
    SurvivalRSX fb;if(!survivalRSXInit(fb)){free(frame.pixels);runtimeFree(g);return 4;}
    while(running){sysUtilCheckCallback();PS3Input in=ps3InputPoll();runtimeTick(g,in.moveX,in.moveY,in.attack,in.interact,1.0f/60.0f);renderRuntime(g,frame);survivalRSXPresent(fb,frame.pixels,frame.width,frame.height);if(in.pause)running=false;}
    survivalRSXShutdown(fb);free(frame.pixels);runtimeFree(g);return 0;
}
#else
int main(){RuntimeGame g;if(!runtimeInit(g,64,64,0x5A17u))return 2;RenderFrame frame={640,480,(uint32_t*)malloc(640*480*sizeof(uint32_t))};if(!frame.pixels){runtimeFree(g);return 3;}RenderEntity entities[29];int n=0;entities[n++]={g.player.x,g.player.y,0};for(int i=0;i<g.zombieCount&&n<29;i++)if(g.zombies[i].alive)entities[n++]={g.zombies[i].x,g.zombies[i].y,1};for(int i=0;i<g.lootCount&&n<29;i++)if(g.loot[i].available)entities[n++]={g.loot[i].x,g.loot[i].y,2};RenderHUD hud={g.player.hp,g.player.hunger,g.player.thirst,g.player.inventory[0],g.player.inventory[1],g.player.inventory[2],g.gameOver};renderWorld(frame,g.player.x,g.player.y,entities,n,&hud);for(int i=0;i<600;i++)runtimeTick(g,(i%120<60)?0.35f:-0.35f,0.1f,(i%30==0),false,1.0f/60.0f);std::printf("Survival runtime render smoke: entities %d | HP %.1f | kills %d | position %.2f %.2f\n",n,g.player.hp,g.kills,g.player.x,g.player.y);free(frame.pixels);runtimeFree(g);return 0;}
#endif
