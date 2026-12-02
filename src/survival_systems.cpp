#include "survival_systems.h"
#include <cmath>
void systemsInit(SurvivorState&s,HouseState h[4],HouseDoor d[4]){s.inventory[0]=3;s.inventory[1]=2;s.inventory[2]=0;s.inventory[3]=0;s.inventory[4]=0;s.inventory[5]=0;s.inventory[6]=0;s.inventory[7]=0;s.weaponDurability=100;s.barricadeBoards=0;s.indoors=false;s.currentHouse=-1;for(int i=0;i<4;i++){h[i].visited=false;for(int j=0;j<4;j++)h[i].loot[j]=(i+j)%3;d[i]={(float)(i*4-6),(float)(i%2?5:-5),false,false};}}
bool systemsInteractDoor(SurvivorState&s,HouseDoor d[4],float px,float py){for(int i=0;i<4;i++){float dx=px-d[i].x,dy=py-d[i].y;if(dx*dx+dy*dy<=1.8f){if(d[i].locked)return false;d[i].open=!d[i].open;if(d[i].open){s.indoors=true;s.currentHouse=i;}else if(s.currentHouse==i){s.indoors=false;s.currentHouse=-1;}return true;}}return false;}
bool systemsLootHouse(SurvivorState&s,HouseState&h,int slot){if(slot<0||slot>=4||h.loot[slot]<0)return false;int id=h.loot[slot];if(s.inventory[id]>=99)return false;s.inventory[id]++;h.loot[slot]=-1;h.visited=true;return true;}
bool systemsMelee(SurvivorState&s,int&hp,float d){if(d>1.4f||hp<=0||s.weaponDurability<=0)return false;hp-=25;s.weaponDurability-=2;if(hp<0)hp=0;return true;}
bool systemsBarricade(SurvivorState&s,HouseDoor&d){if(s.barricadeBoards<3||d.open)return false;s.barricadeBoards-=3;d.locked=true;return true;}
