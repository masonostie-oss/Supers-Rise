#include "game_copy.cpp"
int main(){
 remove("save.txt");hero=0;enterHub();printf("hub %d world %zu\n",hubMode,world.size());
 P.p={-8,0,-4};hubUse();printf("locker -> %s\n",heroName[hero]);
 P.p={8,0,-4};hubUse();printf("rack locked msg: %s\n",hubMsg.c_str());
 P.p={0,0,-6};hubUse();printf("console -> mission %d\n",level+1);level=0;
 for(int i=0;i<30;i++)step(1/60.f);P.p={0,0,7};for(int i=0;i<90;i++)step(1/60.f);printf("launch requested %d\n",launchReq);
 if(launchReq){launchReq=false;hubMode=false;mission=true;phase=0;restart();}
 for(int i=0;i<3600&&!done();i++){P.hp=100;int w=steps[phase].win;if(w==0||w==4)P.p=steps[phase].to;else for(auto&e:foes)e.hp=0;step(1/60.f);}
 printf("mission done %d cleared %d best %.1f\n",done(),cleared,bestT[0]);
 enterHub();P.p={8,0,-4};hubUse();printf("outfit now %d\n",outfit[hero]);
 hero=2;level=1;saveGame();hero=0;level=0;outfit[2]=0;loadGame();printf("reload: hero %d level %d outfit %d\n",hero,level,outfit[hero]);
 hero=1;enterHub();P.p={0,0,0};C=Cam{};C.yaw=0;clk=1;render(P.p);SDL_Surface*s=SDL_CreateSurfaceFrom(W,H,SDL_PIXELFORMAT_ARGB8888,fb,W*4);SDL_SaveBMP(s,"hub.bmp");
 for(int i=0;i<36000;i++){I.mx=rand()%3-1;I.mz=rand()%3-1;I.jump=rand()%30==0;I.strike=rand()%9==0;step(1/60.f);}printf("hub fuzz ok\n");
}
