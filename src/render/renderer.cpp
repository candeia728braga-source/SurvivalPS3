#include "renderer.h"
#include <cmath>
#include <algorithm>
static uint32_t rgb(unsigned r,unsigned g,unsigned b){return 0xff000000u|(r<<16)|(g<<8)|b;}
static void put(RenderFrame&f,int x,int y,uint32_t c){if(x>=0&&y>=0&&x<f.width&&y<f.height)f.pixels[y*f.width+x]=c;}
static void line(RenderFrame&f,int x0,int y0,int x1,int y1,uint32_t c){int dx=std::abs(x1-x0),sx=x0<x1?1:-1,dy=-std::abs(y1-y0),sy=y0<y1?1:-1,e=dx+dy;for(;;){put(f,x0,y0,c);if(x0==x1&&y0==y1)break;int e2=2*e;if(e2>=dy){e+=dy;x0+=sx;}if(e2<=dx){e+=dx;y0+=sy;}}}
static void diamond(RenderFrame&f,int cx,int cy,int rx,int ry,uint32_t c){for(int y=-ry;y<=ry;y++){int span=rx*(ry-std::abs(y))/std::max(1,ry);for(int x=-span;x<=span;x++)put(f,cx+x,cy+y,c);}}
static void rect(RenderFrame&f,int x,int y,int w,int h,uint32_t c){for(int yy=y;yy<y+h;yy++)for(int xx=x;xx<x+w;xx++)put(f,xx,yy,c);}
static void project(float wx,float wy,float camx,float camy,int width,int height,int &sx,int &sy){float x=wx-camx,y=wy-camy;sx=(int)((x-y)*24+width/2);sy=(int)((x+y)*12+height/2);}
static void tree(RenderFrame&f,int x,int y){diamond(f,x,y,13,7,rgb(45,62,42));rect(f,x-3,y-17,6,17,rgb(85,62,42));diamond(f,x,y-24,13,12,rgb(40,86,43));diamond(f,x-6,y-30,8,8,rgb(54,105,51));diamond(f,x+7,y-27,8,8,rgb(48,94,46));}
static void building(RenderFrame&f,int x,int y,int seed){uint32_t wall=seed%3==0?rgb(122,105,83):(seed%3==1?rgb(106,112,101):rgb(138,91,76));uint32_t roof=seed%2?rgb(75,66,61):rgb(95,72,58);diamond(f,x,y,34,17,rgb(76,76,70));rect(f,x-16,y-40,32,40,wall);rect(f,x-11,y-31,8,11,rgb(42,52,57));rect(f,x+4,y-31,8,11,rgb(42,52,57));rect(f,x-5,y-15,10,15,rgb(56,43,34));line(f,x-16,y-40,x,y-50,roof);line(f,x,y-50,x+16,y-40,roof);line(f,x-16,y-40,x+16,y-40,roof);line(f,x-16,y-40,x-16,y-1,rgb(83,72,62));line(f,x+16,y-40,x+16,y-1,rgb(83,72,62));}
void renderWorld(RenderFrame&f,float camx,float camy,const RenderEntity*e,int count,const RenderHUD*hud){
 for(int y=0;y<f.height;y++)for(int x=0;x<f.width;x++)f.pixels[y*f.width+x]=rgb(22,28,29);
 // Ground tile field, alternating worn grass.
 for(int gy=-16;gy<=16;gy++)for(int gx=-16;gx<=16;gx++){int sx,sy;project((float)gx,(float)gy,camx,camy,f.width,f.height,sx,sy);uint32_t c=((gx*3+gy*5)&1)?rgb(57,79,52):rgb(65,88,57);diamond(f,sx,sy,24,12,c);}
 // Dirt road crossing the neighborhood.
 for(int gy=-16;gy<=16;gy++){if(gy>=-1&&gy<=1){for(int gx=-16;gx<=16;gx++){int sx,sy;project((float)gx,(float)gy,camx,camy,f.width,f.height,sx,sy);diamond(f,sx,sy,24,12,rgb(92,82,70));}}}
 for(int gx=-16;gx<=16;gx++)if(gx>=-1&&gx<=1){for(int gy=-16;gy<=16;gy++){int sx,sy;project((float)gx,(float)gy,camx,camy,f.width,f.height,sx,sy);diamond(f,sx,sy,24,12,rgb(92,82,70));}}
 // Road edge details and scattered scenery.
 for(int gy=-12;gy<=12;gy+=4)for(int gx=-12;gx<=12;gx+=4){if((gx*gy)%3==0 && (gx<-2||gx>2) && (gy<-2||gy>2)){int sx,sy;project((float)gx,(float)gy,camx,camy,f.width,f.height,sx,sy);tree(f,sx,sy);}}
 // Small buildings around the roads.
 for(int by=-10;by<=10;by+=5)for(int bx=-10;bx<=10;bx+=5){if(std::abs(bx)<=2||std::abs(by)<=2)continue;int sx,sy;project((float)bx,(float)by,camx,camy,f.width,f.height,sx,sy);if(sx<-60||sx>f.width+60||sy<-60||sy>f.height+60)continue;building(f,sx,sy,(bx+by));}
 // Road lane dashes, sidewalks and damaged asphalt patches.
 for(int k=-14;k<=14;k+=3){int sx,sy;project((float)k,0,camx,camy,f.width,f.height,sx,sy);rect(f,sx-5,sy-2,10,3,rgb(160,145,116));project(0,(float)k,camx,camy,f.width,f.height,sx,sy);rect(f,sx-2,sy-5,3,10,rgb(160,145,116));}
 for(int gy=-13;gy<=13;gy+=5)for(int gx=-13;gx<=13;gx+=5){if((gx+gy)%4==0&&(gx<-3||gx>3)&&(gy<-3||gy>3)){int sx,sy;project((float)gx,(float)gy,camx,camy,f.width,f.height,sx,sy);diamond(f,sx+5,sy+4,8,4,rgb(45,43,40));rect(f,sx-3,sy-8,4,4,rgb(115,93,67));}}
 // Ground loot and entities are drawn with a simple depth order.
 // Characters: layered silhouettes with shadow, limbs, torso and face details.
 for(int i=0;i<count;i++){
   int sx,sy;project(e[i].x,e[i].y,camx,camy,f.width,f.height,sx,sy);
   if(e[i].kind==2){ // loot: small supply bundle
     diamond(f,sx,sy+2,8,4,rgb(40,42,35));rect(f,sx-4,sy-10,8,8,rgb(126,91,47));rect(f,sx-3,sy-9,6,6,rgb(174,137,70));rect(f,sx-1,sy-9,2,6,rgb(70,56,42));
   } else {
     bool player=e[i].kind==0;
     uint32_t shirt=player?rgb(42,112,174):rgb(116,65,50),skin=player?rgb(194,157,121):rgb(115,95,72),pants=player?rgb(43,49,62):rgb(60,55,48);
     diamond(f,sx,sy+1,10,5,rgb(31,35,29));
     // legs and boots
     rect(f,sx-5,sy-9,4,10,pants);rect(f,sx+1,sy-9,4,10,pants);rect(f,sx-6,sy-1,5,3,rgb(32,30,28));rect(f,sx+1,sy-1,5,3,rgb(32,30,28));
     // torso, arms and head
     rect(f,sx-5,sy-19,10,11,shirt);rect(f,sx-8,sy-17,3,9,shirt);rect(f,sx+5,sy-17,3,9,shirt);rect(f,sx-8,sy-9,3,3,skin);rect(f,sx+5,sy-9,3,3,skin);
     rect(f,sx-4,sy-25,8,7,skin);rect(f,sx-5,sy-26,10,3,player?rgb(48,48,43):rgb(79,76,58));
     if(!player){rect(f,sx-3,sy-22,2,2,rgb(220,45,32));rect(f,sx+1,sy-22,2,2,rgb(220,45,32));rect(f,sx-2,sy-18,4,2,rgb(65,48,42));}
     else {rect(f,sx-2,sy-22,1,1,rgb(35,35,30));rect(f,sx+1,sy-22,1,1,rgb(35,35,30));}
   }
 }
 // Compact HUD with colored bars and survival counters; no font dependency yet.
 if(hud){rect(f,8,8,150,44,rgb(18,22,22));auto bar=[&](int y,float v,uint32_t c){rect(f,14,y,110,7,rgb(60,60,60));rect(f,14,y, (int)(110*std::max(0.f,std::min(100.f,v))/100.f),7,c);};bar(15,hud->health,rgb(185,45,38));bar(26,hud->hunger,rgb(190,135,40));bar(37,hud->thirst,rgb(40,125,185));rect(f,130,15,4,4,rgb(235,235,235));rect(f,130,26,4,4,rgb(235,235,235));rect(f,130,37,4,4,rgb(235,235,235));}
 if(hud&&hud->gameOver){rect(f,f.width/2-80,f.height/2-24,160,48,rgb(35,15,15));rect(f,f.width/2-72,f.height/2-16,144,32,rgb(110,30,25));}
}

