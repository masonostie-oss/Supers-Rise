#pragma once
// code-built figure with torso lean and independent arms
static float floorAt(V p){float y=0;for(auto&b:world)if(p.x>b.lo.x&&p.x<b.hi.x&&p.z>b.lo.z&&p.z<b.hi.z&&b.hi.y<=p.y+.1f)y=std::max(y,b.hi.y);return y;}
static void shadow(V p,float r){float y=floorAt(p)+.02f;quad({p.x-r,y,p.z},{p.x,y,p.z-r},{p.x+r,y,p.z},{p.x,y,p.z+r},0xff1b1e26);}
static void building(float x,float z,float h,float yaw,int i){
 box({x-2.6f,0,z-2.6f},{x+2.6f,h,z+2.6f},i%2?0xb0a48e:0x97939a);
 for(float y=3;y<h-1;y+=2.5f)box({-1.8f,y,-2.75f},{1.8f,y+.35f,2.75f},(i+(int)y)%3?0x8a7a40:0x3f6f8a,{x,0,z},yaw);}
static void scenery(){ // skyline around the playfield, plus light strips on the walls
 for(float z=-mhz-14;z<=mhz+14;z+=8){if(std::fabs(z-eye.z)>75)continue;
  for(int s:{-1,1}){int i=(int)((z+100)/8)*2+(s>0);building(s*(mhx+8+(i*13%5)),z,8+(i*37%17),1.5708f,i);}}
 for(float x=-mhx-6;x<=mhx+6;x+=8){if(std::fabs(x-eye.x)>75)continue;
  for(int s:{-1,1}){int i=(int)((x+100)/8)*2+(s>0)+7;building(x,s*(mhz+10+(i*7%4)),8+(i*37%17),0,i);}}
 box({-mhx,5.7f,-mhz-.05f},{mhx,5.9f,.05f-mhz},0x40c8ff);box({-mhx,5.7f,mhz-.05f},{mhx,5.9f,mhz+.05f},0x40c8ff);
 box({-mhx-.05f,5.7f,-mhz},{.05f-mhx,5.9f,mhz},0xff8040);box({mhx-.05f,5.7f,-mhz},{mhx+.05f,5.9f,mhz},0xff8040);
}
static V trail[10];
#include "character.h"
static void drawHub(){
 bool wi=ink;ink=false;Look me=lookFor(hero);
 box({-1.8f,0,6.2f},{1.8f,.05f,7.8f},padT>0?0xb0ffd0:0x60e0a0);box({-1.6f,1.2f,-9.45f},{1.6f,1.9f,-9.35f},0x60e0ff);
 box({-9.3f,.2f,-5.35f},{-6.7f,2.4f,-5.3f},me.top);box({7.f,.3f,-5.35f},{7.9f,1.5f,-5.3f},me.top);box({8.1f,.3f,-5.35f},{9.f,1.5f,-5.3f},me.trim);
 ink=wi;
 for(int s=0;s<3;s++){int h=npcHero(s);V d=P.p-npcPos[s];shadow(npcPos[s],.6f);
  rig={npcPos[s],std::atan2(d.x,-d.z),0,h==3?1.12f:1.f};thrust=0;V hand[2];person(walkPose(0,0,false,s*2.f),lookFor(h),0,hand);}
}
static bool proj(V p,float&x,float&y){V t=p-eye;float z=dot(t,cf);if(z<.5f)return false;x=W/2+dot(t,cr)*focal/z;y=H/2-dot(t,cu)*focal/z;return true;}
static void label(SDL_Renderer*r,V p,const std::string&s){float x,y;if(proj(p,x,y))SDL_RenderDebugText(r,x-s.size()*4,y,s.c_str());}
static void hubHud(SDL_Renderer*r){
 const char*mn[]={"The Silent Coup","Stolen Fire","Blackout","Flooded Line"};char b[96];
 snprintf(b,96,"MISSION %d: %s",level+1,mn[level]);std::string m=b;
 if(cleared>>level&1){snprintf(b,96,"  [CLEARED %d:%02d]",(int)bestT[level]/60,(int)bestT[level]%60);m+=b;}
 label(r,{0,2.5f,-8},"MISSION CONSOLE (E: next)");label(r,{0,2.2f,-8},m);
 label(r,{-8,3.3f,-5},std::string("HERO LOCKER: ")+heroName[hero]+" (E: next)");
 label(r,{8,2.2f,-5},"OUTFIT "+std::to_string(outfit[hero]+1)+" (E: next)");
 label(r,{0,1.2f,7},padT>0?"LAUNCHING...":"LAUNCH PAD: stand here");
 for(int s=0;s<3;s++)label(r,npcPos[s]+V{0,2.5f,0},std::string(heroName[npcHero(s)])+" (E: talk)");
 SDL_RenderDebugTextFormat(r,10,24,"BUNKER HUB   missions cleared %d/4   outfits unlocked %d",__builtin_popcount(cleared),unlocked());
 if(hubMsgT>0)SDL_RenderDebugText(r,40,H-30,hubMsg.c_str());
 if(padT>0){SDL_FRect f{W/2-50.f,H-60.f,std::min(padT,1.f)*100,6};SDL_RenderFillRect(r,&f);}
}
static void actors(V pp){
 ink=true;static float last=0;adt=std::clamp(clk-last,0.f,.05f);last=clk;
 for(auto&e:foes){if(e.hp<=0)continue;
  shadow(e.p,e.kind==4?1.6f:.6f);bs=e.kind==4?2.3f:1;
  Uint32 c=e.flash>0?0xffffff:e.st==3?0x8866dd:foeColor(e.kind);
  if(e.kind==3){box({-.5f,0,-.5f},{.5f,.4f,.5f},0x30333a,e.p);box({-.12f,.4f,-.12f},{.12f,1.5f,.12f},0x8a8f99,e.p);
   box({-.35f,1.2f,-.35f},{.35f,1.7f,.35f},c,e.p,clk*3);}
  else if(e.kind==0){box({-.4f,.75f,-.4f},{.4f,1.25f,.4f},c,e.p,e.yaw);box({-.9f,1.3f,-.1f},{.9f,1.36f,.1f},0x30333a,e.p,clk*20);
   box({-.12f,.9f,-.46f},{.12f,1.1f,-.4f},0xff3030,e.p,e.yaw);}
  else{drawFoe(e,c);
   if(e.kind==1)box({-.75f,.35f,e.st==3?.1f:-.6f},{.35f,1.6f,e.st==3?.2f:-.5f},0x9fc4d8,e.p,e.yaw);}
  if(e.st==1){Uint32 w=e.t<T.counterWin?0xffffff:0xffd000; // white = counter now
   box({-.1f,2.45f,-.1f},{.1f,2.9f,.1f},w,e.p);box({-.1f,2.2f,-.1f},{.1f,2.35f,.1f},w,e.p);}
  if(e.st==3)box({-.4f,2.2f,-.06f},{.4f,2.3f,.06f},0xc0a0ff,e.p,clk*8);
  bs=1;}
 for(auto&q:shots)box({-.15f,-.15f,-.15f},{.15f,.15f,.15f},q.mine?0x60e0ff:0xff5050,q.p,clk*10);
 for(auto&q:sparks){float z=q.size;box({-z,-z,-z},{z,z,z},q.col,q.p,q.size>.1f?q.life*9:0);}
 if(D.state)for(int i=1;i<10;i++){float z=.2f-i*.018f;box({-z,-z*.3f,-z},{z,z*.3f,z},0xc89a30,trail[i]);}
 if(mission&&chaseSpd!=0){ink=false;box({.1f-mhx,0,wallZ-.4f},{mhx-.1f,7,wallZ+.4f},0x3a2468);ink=true;} // blackout front
 if(hubMode)drawHub();
 if(beaconOn())box({-.15f,0,-.15f},{.15f,5,.15f},0x60ffb0,beacon(),clk*2);
 shadow(pp,.6f);
 drawPlayer(pp);
 for(auto&q:props){float a=q.st==2?clk*9:0;
  if(q.car){box({-1.f,.1f,-1.8f},{1.f,.8f,1.8f},0xb8503c,q.p,a);box({-.85f,.8f,-.8f},{.85f,1.4f,.8f},0x8fb8c8,q.p,a);}
  else box({-.5f,0,-.5f},{.5f,.8f,.5f},0x6a6e78,q.p,a);}
 if(hero==2){Uint32 blade=heat>=50?0xffd040:0xc85a20;
  if(D.state==0){}
  else if(len(D.v)<1)box({-.07f,-.3f,-.07f},{.07f,1.5f,.07f},blade,D.p);
  else box({-.9f,-.06f,-.1f},{.9f,.06f,.1f},blade,D.p,D.t*20);}
 if(hero==1){
  if(lockId>=0&&lockId<(int)foes.size()&&foes[lockId].hp>0)box({-.12f,2.3f,-.12f},{.12f,2.54f,.12f},0x40ff80,foes[lockId].p,clk*6);}
}
