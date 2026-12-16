#include "game_copy.cpp"
int main(){
 for(int h=0;h<4;h++)for(int k=0;k<4;k++){hero=h;mission=false;restart();world.resize(4);props.clear();foes.clear();P=Player{};P.p={0,0,0};I=In{};clk=1;
  if(k==1){P.v={0,0,-9};P.walk=1.2f;} if(k==2){P.atk=.06f;P.combo=0;}
  if(k==3){if(h==0){foes.push_back({2,{0,0,0},2});foes[0].st=1;foes[0].t=.2f;P.p={0,-50,0};}else{P.ground=false;I.held=true;jetK=h==1?1.f:0;}}
  C=Cam{};C.yaw=3.14159f-.6f+(k==1?-.8f:0);C.pitch=-.12f;render(V{0,0,0}+(k==3&&h==0?V{0,0,0}:V{}));
  if(k==3&&h==0){foes[0].p={0,0,0};render({0,0,0});}
  SDL_Surface*s=SDL_CreateSurfaceFrom(W,H,SDL_PIXELFORMAT_ARGB8888,fb,W*4);char n[16];snprintf(n,16,"p%d%d.bmp",h,k);SDL_SaveBMP(s,n);}
}
