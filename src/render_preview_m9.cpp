#include "game.h"
#include "game_render_bridge.h"
#include "render/renderer.h"
#include <cstdio>
#include <cstdlib>
int main(){
 Game g;gameInit(g);
 // Simulated short gameplay sequence, for a deterministic visual snapshot.
 for(int i=0;i<240;i++){float dx=(i<120)?0.55f:0.0f;float dy=(i>=120)?0.45f:0.0f;gameUpdate(g,dx,dy,(i%30==0),false,1.0f/60.0f);}
 RenderEntity e[40];int n=gameBuildRenderEntities(g,e,40);RenderHUD h=gameBuildHUD(g);float cx,cy;gameCamera(g,cx,cy);
 const int W=640,H=480;uint32_t *pix=(uint32_t*)malloc(W*H*sizeof(uint32_t));if(!pix)return 2;RenderFrame f={W,H,pix};renderWorld(f,cx,cy,e,n,&h);
 FILE*out=fopen("preview_m10.ppm","wb");if(!out){free(pix);return 3;}fprintf(out,"P6\n%d %d\n255\n",W,H);for(int i=0;i<W*H;i++){unsigned char rgb[3]={(unsigned char)(pix[i]>>16),(unsigned char)(pix[i]>>8),(unsigned char)pix[i]};fwrite(rgb,1,3,out);}fclose(out);free(pix);printf("Milestone 9 preview: %d entities, camera %.2f %.2f, kills %d\n",n,cx,cy,g.kills);return 0;}
