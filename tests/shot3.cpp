#include "game_copy.cpp"
int main(){
 level=2;hero=1;mission=true;phase=0;restart();C=Cam{};clk=1;
 for(int i=0;i<2;i++){render(P.p);SDL_Surface*s=SDL_CreateSurfaceFrom(W,H,SDL_PIXELFORMAT_ARGB8888,fb,W*4);SDL_SaveBMP(s,i?"m3b.bmp":"m3a.bmp");P.p={0,0,5};C.yaw=3.14159f;}
 printf("arena %.0f x %.0f, walls %zu\n",mhx,mhz,world.size());
}
