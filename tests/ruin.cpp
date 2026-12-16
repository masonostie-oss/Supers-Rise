#include "game_copy.cpp"
int main(){
 remove("save.txt");remove("mission4.txt");
 for(int h=0;h<4;h++){level=3;hero=h;hubMode=false;mission=true;phase=0;restart();
  for(int i=0;i<9000&&!done();i++){P.hp=100;int w=steps[phase].win;if(w==0||w==4)P.p=steps[phase].to;else for(auto&e:foes)e.hp=0;step(1/60.f);}
  printf("M4 %s done=%d bad=%d\n",heroName[h],done(),badLines);}
 level=3;hero=0;mission=true;phase=2;restart();
 Foe&r=foes[0];r.p={0,0,-3};P.p={0,0,0};float hp0=r.hp;
 for(int i=0;i<600;i++){P.hp=100;C.yaw=0;I.strike=i%15==0;step(1/60.f);P.p={0,0,0};}
 printf("melee mashing: adapt=%d usage m%.1f r%.1f a%.1f e%.1f; ruin hp %.0f -> %.0f\n",adaptKind(),usage[0],usage[1],usage[2],usage[3],hp0,foes[0].hp);
 level=3;hero=1;phase=2;restart();usage[1]=10;printf("ranged habit -> adapt %d\n",adaptKind());
 C=Cam{};clk=1;foes[0].p={0,0,-4};P.p={0,0,0};render(P.p);SDL_Surface*s=SDL_CreateSurfaceFrom(W,H,SDL_PIXELFORMAT_ARGB8888,fb,W*4);SDL_SaveBMP(s,"ruin.bmp");
 for(int h=0;h<4;h++){hero=h;level=3;mission=true;phase=2;restart();for(int i=0;i<18000;i++){P.hp=100;I.mx=rand()%3-1;I.mz=rand()%3-1;I.jump=rand()%30==0;I.strike=rand()%9==0;I.thr=rand()%40==0;I.dodge=rand()%50==0;I.fire=rand()%2;I.held=rand()%2;step(1/60.f);}}
 printf("fuzz ok\n");
}
