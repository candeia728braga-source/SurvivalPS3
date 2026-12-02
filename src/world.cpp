#include "world.h"
#include <cstdlib>
#include <cstring>
int worldInit(WorldMap &m,int w,int h){if(w<1||h<1)return 0;m.width=w;m.height=h;m.tiles=new WorldTile[w*h];memset(m.tiles,0,sizeof(WorldTile)*w*h);return 1;}
void worldFree(WorldMap&m){delete[] m.tiles;m.tiles=0;m.width=m.height=0;}
WorldTile worldGet(const WorldMap&m,int x,int y){WorldTile empty={2,0};if(!m.tiles||x<0||y<0||x>=m.width||y>=m.height)return empty;return m.tiles[y*m.width+x];}
void worldSet(WorldMap&m,int x,int y,unsigned char t,unsigned char v){if(m.tiles&&x>=0&&y>=0&&x<m.width&&y<m.height){m.tiles[y*m.width+x].type=t;m.tiles[y*m.width+x].variant=v;}}
bool worldBlocked(const WorldMap&m,int x,int y){unsigned char t=worldGet(m,x,y).type;return t==2||t==4;}
static unsigned int rng(unsigned int &s){s=s*1664525u+1013904223u;return s;}
void worldGenerate(WorldMap&m,unsigned int seed){if(!m.tiles)return;for(int y=0;y<m.height;y++)for(int x=0;x<m.width;x++){worldSet(m,x,y,0,(unsigned char)(rng(seed)%4));}
 // road cross, plus roadside lots and simple building shells
 int cx=m.width/2,cy=m.height/2;for(int x=0;x<m.width;x++)for(int dy=-1;dy<=1;dy++)worldSet(m,x,cy+dy,1,0);for(int y=0;y<m.height;y++)for(int dx=-1;dx<=1;dx++)worldSet(m,cx+dx,y,1,0);
 // four compact buildings with open door tiles and interior floors
 for(int b=0;b<4;b++){int bx=(b&1)?cx+5:cx-10,by=(b&2)?cy+5:cy-10;for(int y=by;y<by+6;y++)for(int x=bx;x<bx+6;x++){worldSet(m,x,y,5,(unsigned char)(rng(seed)%3));if(x==bx||x==bx+5||y==by||y==by+5)worldSet(m,x,y,2,0);}worldSet(m,bx+2,by+5,3,0);worldSet(m,bx+3,by,4,0);worldSet(m,bx+5,by+2,4,0);}
 // scattered rubble/loot markers represented as tile variant on grass
 for(int i=0;i<20;i++){int x=(int)(rng(seed)%m.width),y=(int)(rng(seed)%m.height);if(worldGet(m,x,y).type==0)worldSet(m,x,y,6,(unsigned char)(rng(seed)%4));}}
