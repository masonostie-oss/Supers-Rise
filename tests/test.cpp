#include "game_copy.cpp"
int main(){
 remove("mission1.txt");remove("mission2.txt");
 for(level=0;level<3;level++)for(int h=0;h<4;h++){hero=h;mission=true;phase=0;restart();
  for(int i=0;i<9000&&!done();i++){P.hp=100;int w=steps[phase].win;if(w==0||w==4)P.p=steps[phase].to;else for(auto&e:foes)e.hp=0;D=Disc{};props.clear();step(1/60.f);}
  printf("M%d %s done=%d bad=%d\n",level+1,heroName[h],done(),badLines);}
 {hero=0;level=2;mission=true;phase=0;restart();P.p.z=wallZ+1;float hp=P.hp;for(int i=0;i<30;i++)step(1/60.f);printf("behind the front: hp %.0f -> %.0f\n",hp,P.hp);}
 for(int h=0;h<4;h++){hero=h;mission=false;restart();P=Player{};P.p={0,0,0};P.yaw=0;C=Cam{};C.yaw=3.14159f;C.pitch=-.1f;render(P.p);
  SDL_Surface*s=SDL_CreateSurfaceFrom(W,H,SDL_PIXELFORMAT_ARGB8888,fb,W*4);char n[16];snprintf(n,16,"c%d.bmp",h);SDL_SaveBMP(s,n);}
}
