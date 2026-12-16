// Protocol Zero - Stage 6: Mission 1 (Bastion), wave arena, Vector, Solari, Crag. All art and sound is generated in code.
#define SDL_MAIN_HANDLED
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <vector>
#include <direct.h>

#include "engine/math.h"
#include "engine/tuning.h"
#include "game/state.h"
#include "game/combat.h"
#include "game/crag.h"
#include "game/mission.h"
#include "game/hub.h"
#include "game/vector.h"
#include "game/enemies.h"
#include "game/movement.h"
#include "engine/render.h"
#include "game/art.h"
#include "game/camera.h"

// HUD is drawn by SDL on the CPU, then turned into quads: one per run of same-coloured pixels
static void gpuHud(SDL_Surface*s){
 for(int y=0;y<H;y++){const Uint32*row=(const Uint32*)((const Uint8*)s->pixels+y*s->pitch);
  for(int x=0;x<W;){Uint32 c=row[x];int e=x+1;while(e<W&&row[e]==c)e++;
   if(c>>24)gquad(x/(W/2.f)-1,1-(y+1)/(H/2.f),e/(W/2.f)-1,1-y/(H/2.f),0,c);x=e;}}
}
int main(int,char**){
 SDL_SetMainReady();
 if(const char*base=SDL_GetBasePath()){ // keep tuning.ini beside the exe
  _chdir(base);}
 if(!SDL_Init(SDL_INIT_VIDEO|SDL_INIT_GAMEPAD|SDL_INIT_AUDIO)){SDL_ShowSimpleMessageBox(0,"SDL error",SDL_GetError(),0);return 1;}
 SDL_Window*win;SDL_Renderer*ren;
 win=SDL_CreateWindow("Protocol Zero - Stage 15",1280,720,SDL_WINDOW_RESIZABLE);SDL_Surface*hud=nullptr;
 if(win&&!SDL_GetPathInfo("software.txt",nullptr)){ // create software.txt beside the exe to force the old renderer
  gdev=SDL_CreateGPUDevice(SDL_GPU_SHADERFORMAT_SPIRV,false,nullptr);
  useGpu=gdev&&SDL_ClaimWindowForGPUDevice(gdev,win)&&gpuInit(SDL_GetGPUSwapchainTextureFormat(gdev,win));
  if(!useGpu&&gdev){SDL_DestroyGPUDevice(gdev);gdev=nullptr;}
 }
 if(useGpu){hud=SDL_CreateSurface(W,H,SDL_PIXELFORMAT_ARGB8888);ren=SDL_CreateSoftwareRenderer(hud);}
 else ren=win?SDL_CreateRenderer(win,nullptr):nullptr;
 if(!ren){
  SDL_ShowSimpleMessageBox(0,"SDL error",SDL_GetError(),0);return 1;}
 if(!useGpu)SDL_SetRenderVSync(ren,1),SDL_SetRenderLogicalPresentation(ren,W,H,SDL_LOGICAL_PRESENTATION_LETTERBOX);
 SDL_Texture*tex=SDL_CreateTexture(ren,SDL_PIXELFORMAT_ARGB8888,SDL_TEXTUREACCESS_STREAMING,W,H);
 SDL_SetWindowRelativeMouseMode(win,false);
 SDL_AudioSpec as{SDL_AUDIO_F32,1,22050};snd=SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK,&as,nullptr,nullptr);if(snd)SDL_ResumeAudioStreamDevice(snd);
 tuning();loadGame();restart();
 bool paused=true,title=true;
 Uint64 last=SDL_GetTicksNS();float acc=0,reload=0;V prev=P.p;bool run=true,rt=false,lt=false;
 while(run){
  Uint64 now=SDL_GetTicksNS();float dt=std::min((now-last)*1e-9f,.1f);last=now;
  SDL_Event e;
  while(SDL_PollEvent(&e)){
   if(e.type==SDL_EVENT_QUIT)run=false;
   if(e.type==SDL_EVENT_WINDOW_FOCUS_LOST&&!paused){paused=true;SDL_SetWindowRelativeMouseMode(win,false);}
   if(e.type==SDL_EVENT_GAMEPAD_ADDED&&!pad)pad=SDL_OpenGamepad(e.gdevice.which);
   if(e.type==SDL_EVENT_GAMEPAD_REMOVED&&pad&&e.gdevice.which==SDL_GetGamepadID(pad)){SDL_CloseGamepad(pad);pad=nullptr;}
   if(e.type==SDL_EVENT_KEY_DOWN&&!e.key.repeat){auto k=e.key.scancode;
    if(!paused&&k>=SDL_SCANCODE_1&&k<=SDL_SCANCODE_3)power=k-SDL_SCANCODE_1;
    if(k==SDL_SCANCODE_N&&title){level=(level+1)%4;phase=0;}
    if(k==SDL_SCANCODE_H&&title)pick=(pick+1)%4;
    if(k==SDL_SCANCODE_5&&title){hero=3;mission=false;restart();paused=title=false;SDL_SetWindowRelativeMouseMode(win,true);}
    if(k==SDL_SCANCODE_4&&title){hero=2;mission=false;restart();paused=title=false;SDL_SetWindowRelativeMouseMode(win,true);}
    if(k==SDL_SCANCODE_E){I.slam=true;if(hubMode&&!paused)hubUse();}
    if(k==SDL_SCANCODE_RETURN&&!paused&&mission&&done())enterHub();
    if(k==SDL_SCANCODE_3&&title){hero=1;mission=false;restart();paused=title=false;SDL_SetWindowRelativeMouseMode(win,true);}
    if((k==SDL_SCANCODE_ESCAPE&&!title)||(k==SDL_SCANCODE_RETURN&&paused)){if(title)enterHub();paused=!paused;title=false;SDL_SetWindowRelativeMouseMode(win,!paused);}
    if(k==SDL_SCANCODE_2&&title){hero=0;mission=false;restart();paused=title=false;SDL_SetWindowRelativeMouseMode(win,true);}
    if(k==SDL_SCANCODE_M&&paused){title=true;hubMode=false;}
    if(k==SDL_SCANCODE_B&&paused&&!title){enterHub();paused=false;SDL_SetWindowRelativeMouseMode(win,true);}
    if(k==SDL_SCANCODE_Q&&paused)run=false;
    if(k==SDL_SCANCODE_SPACE)I.jump=true;
    if(k==SDL_SCANCODE_LSHIFT)I.dodge=true;
    if(k==SDL_SCANCODE_R){if(done())phase=0;restart();}
    if(k==SDL_SCANCODE_F)I.counter=true;}
   if(e.type==SDL_EVENT_MOUSE_MOTION&&!paused){C.yaw+=e.motion.xrel*T.sens;C.pitch-=e.motion.yrel*T.sens;}
   if(e.type==SDL_EVENT_MOUSE_BUTTON_DOWN){if(e.button.button==SDL_BUTTON_LEFT)I.strike=true;if(e.button.button==SDL_BUTTON_RIGHT){if(D.state)I.recall=true;else I.thr=true;}}
   if(e.type==SDL_EVENT_GAMEPAD_BUTTON_DOWN){
    auto gb=e.gbutton.button;
    if(gb==SDL_GAMEPAD_BUTTON_DPAD_LEFT&&title){level=(level+1)%4;phase=0;}
    if(gb==SDL_GAMEPAD_BUTTON_DPAD_UP&&title)pick=(pick+1)%4;
    if(!paused&&gb==SDL_GAMEPAD_BUTTON_DPAD_LEFT)power=0;
    if(!paused&&gb==SDL_GAMEPAD_BUTTON_DPAD_UP)power=1;
    if(!paused&&gb==SDL_GAMEPAD_BUTTON_DPAD_RIGHT)power=2;
    if(gb==SDL_GAMEPAD_BUTTON_LEFT_SHOULDER){I.slam=true;if(hubMode&&!paused)hubUse();}
    if(gb==SDL_GAMEPAD_BUTTON_SOUTH&&!paused&&mission&&done())enterHub();
    if(gb==SDL_GAMEPAD_BUTTON_DPAD_DOWN&&title){hero=3;mission=false;restart();paused=title=false;}
    else if(gb==SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER&&title){hero=2;mission=false;restart();paused=title=false;}
    else if(gb==SDL_GAMEPAD_BUTTON_WEST&&title){hero=1;mission=false;restart();paused=title=false;}
    else if(gb==SDL_GAMEPAD_BUTTON_NORTH&&title){hero=0;mission=false;restart();paused=title=false;}
    else if(e.gbutton.button==SDL_GAMEPAD_BUTTON_START){if(title)enterHub();paused=!paused;title=false;SDL_SetWindowRelativeMouseMode(win,!paused);}
    if(e.gbutton.button==SDL_GAMEPAD_BUTTON_BACK){if(done())phase=0;restart();}
    if(e.gbutton.button==SDL_GAMEPAD_BUTTON_SOUTH)I.jump=true;
    if(e.gbutton.button==SDL_GAMEPAD_BUTTON_EAST)I.dodge=true;
    if(e.gbutton.button==SDL_GAMEPAD_BUTTON_WEST)I.strike=true;
    if(e.gbutton.button==SDL_GAMEPAD_BUTTON_NORTH)I.counter=true;}
  }
  const bool*k=SDL_GetKeyboardState(nullptr);
  I.mx=(float)k[SDL_SCANCODE_D]-k[SDL_SCANCODE_A];I.mz=(float)k[SDL_SCANCODE_W]-k[SDL_SCANCODE_S];
  I.held=k[SDL_SCANCODE_SPACE];I.boost=k[SDL_SCANCODE_LSHIFT];
  I.fire=(SDL_GetMouseState(nullptr,nullptr)&SDL_BUTTON_LMASK)!=0;
  if(pad){
   auto ax=[&](SDL_GamepadAxis a){float v=SDL_GetGamepadAxis(pad,a)/32767.f;return std::fabs(v)<.18f?0.f:v;};
   I.mx+=ax(SDL_GAMEPAD_AXIS_LEFTX);I.mz-=ax(SDL_GAMEPAD_AXIS_LEFTY);
   C.yaw+=ax(SDL_GAMEPAD_AXIS_RIGHTX)*3*dt;C.pitch-=ax(SDL_GAMEPAD_AXIS_RIGHTY)*2*dt;
   I.held|=SDL_GetGamepadButton(pad,SDL_GAMEPAD_BUTTON_SOUTH);
   I.boost|=SDL_GetGamepadButton(pad,SDL_GAMEPAD_BUTTON_EAST);I.fire|=ax(SDL_GAMEPAD_AXIS_RIGHT_TRIGGER)>.5f;
   bool r=ax(SDL_GAMEPAD_AXIS_RIGHT_TRIGGER)>.5f,l=ax(SDL_GAMEPAD_AXIS_LEFT_TRIGGER)>.5f;
   if(r&&!rt){if(D.state)I.recall=true;else I.thr=true;}
   if(l&&!lt)I.recall=true;
   rt=r;lt=l;
  }
  C.pitch=std::clamp(C.pitch,-1.1f,.9f);
  C.fov+=((P.dodge>0?86.f:75.f)-C.fov)*std::min(1.f,10*dt);
  shake=std::max(0.f,shake-dt);P.walk+=len({P.v.x,0,P.v.z})*dt*1.6f;
  for(auto&s:sparks){s.p=s.p+s.v*dt;s.v.y-=15*dt;s.life-=dt;if(s.p.y<.1f&&s.v.y<0){s.v.y*=-.4f;s.v.x*=.7f;s.v.z*=.7f;}}
  std::erase_if(sparks,[](const Spark&s){return s.life<=0;});
  if(paused){I=In{};acc=0;}else acc+=dt;
  while(acc>=1/60.f){prev=P.p;step(1/60.f);acc-=1/60.f;}
  if(launchReq){launchReq=false;hubMode=false;mission=true;phase=0;restart();}
  if((reload+=dt)>1){reload=0;tuning();}
  for(int i=9;i>0;i--)trail[i]=D.state&&!paused?trail[i-1]:trail[i];trail[0]=D.p;
  if(!D.state)for(auto&t:trail)t=P.p+V{0,1.3f,0};
  render(paused?P.p:prev+(P.p-prev)*(acc*60));
  if(useGpu){SDL_SetRenderDrawColor(ren,0,0,0,0);SDL_RenderClear(ren);}
  else{SDL_UpdateTexture(tex,nullptr,fb,W*4);SDL_RenderClear(ren);SDL_RenderTexture(ren,tex,nullptr,nullptr);}
  SDL_SetRenderDrawColor(ren,255,255,255,255);
  SDL_RenderDebugText(ren,10,10,hero==3?"WASD move  hold SPACE super jump  LMB punch  RMB grab/throw  E ground pound  SHIFT dodge":hero==2?"WASD move  LMB greatsword  RMB throw/recall  E slam  F counter  SPACE jump":hero?"WASD move  SPACE hover  SHIFT air jet  LMB fire  F deflect  1/2/3 power":"WASD move  SPACE jump  SHIFT dodge  LMB strike  RMB throw/recall  F counter  R restart  ESC quit");
  if(hubMode)hubHud(ren);
  else if(!mission)SDL_RenderDebugTextFormat(ren,10,24,"wave %d   chain %d   best %d",wave,D.hits,best);
  else{SDL_RenderDebugTextFormat(ren,10,24,"OBJECTIVE: %s",steps[phase].goal.c_str());SDL_RenderDebugText(ren,40,H-30,steps[phase].radio.c_str());
   if(chaseSpd!=0){float dd=chaseSpd>0?wallZ-P.p.z:P.p.z-wallZ;if(dd>0)SDL_RenderDebugTextFormat(ren,10,96,"BLACKOUT FRONT: %dm behind you",(int)dd);else SDL_RenderDebugText(ren,10,96,"IN THE DARK - RUN!");}
   if(steps[phase].win==4)SDL_RenderDebugTextFormat(ren,10,96,"VENTING %d%%",(int)(holdT/.15f));
   if(badLines)SDL_RenderDebugTextFormat(ren,10,80,"mission1.txt: %d line(s) not understood",badLines);
   if(done())SDL_RenderDebugTextFormat(ren,W/2-160,H/2-60,"Time %d:%02d   ENTER: bunker   R: replay",(int)mtime/60,(int)mtime%60);}
  SDL_FRect hb{10,40,200,10};SDL_SetRenderDrawColor(ren,60,20,20,255);SDL_RenderFillRect(ren,&hb);
  hb.w=std::max(0.f,P.hp)*2;SDL_SetRenderDrawColor(ren,80,220,120,255);SDL_RenderFillRect(ren,&hb);
  SDL_SetRenderDrawColor(ren,255,255,255,255);
  if(hero==1){SDL_FRect fb_{10,54,fuel*2,6};SDL_SetRenderDrawColor(ren,80,200,255,255);SDL_RenderFillRect(ren,&fb_);
   SDL_SetRenderDrawColor(ren,255,255,255,255);SDL_RenderDebugTextFormat(ren,10,64,"POWER: %s",power==0?"WEAPONS":power==1?"SHIELDS":"THRUSTERS");}
  if(hero==2){SDL_FRect hr{10,54,heat*2,6};SDL_SetRenderDrawColor(ren,255,140,40,255);SDL_RenderFillRect(ren,&hr);
   SDL_SetRenderDrawColor(ren,255,255,255,255);SDL_RenderDebugText(ren,10,64,heat>=50?"HEAT: E TO SLAM":"HEAT");}
  for(auto&e:foes)if(e.kind==4&&e.hp>0){SDL_FRect g{W/2-140.f,40,e.hp*20,8};SDL_SetRenderDrawColor(ren,190,110,220,255);SDL_RenderFillRect(ren,&g);
   SDL_SetRenderDrawColor(ren,255,255,255,255);SDL_RenderDebugText(ren,W/2-140,52,e.st==3?"COLOSSUS STUNNED - STRIKE TO GRAPPLE":"COLOSSUS");}
  if(hero==3){SDL_FRect pr_{10,54,heat*2,6};SDL_SetRenderDrawColor(ren,220,190,120,255);SDL_RenderFillRect(ren,&pr_);
   SDL_FRect ch{W/2-50.f,H/2+20.f,std::min(charge/.8f,1.f)*100,6};SDL_RenderFillRect(ren,&ch);
   SDL_SetRenderDrawColor(ren,255,255,255,255);SDL_RenderDebugText(ren,10,64,"PRESSURE");}
  for(auto&e:foes)if(e.kind==5&&e.hp>0){int a=adaptKind();const char*n[]={"MELEE (it ripostes)","RANGED (it reflects)","AIR (anti-air volleys)","EVASION (blink strikes)"};
   SDL_FRect g{W/2-140.f,40,e.hp*14,8};SDL_SetRenderDrawColor(ren,220,60,60,255);SDL_RenderFillRect(ren,&g);
   SDL_SetRenderDrawColor(ren,255,255,255,255);SDL_RenderDebugTextFormat(ren,W/2-140,52,"RUIN - reads your habit: %s",a<0?"none yet":n[a]);}
  if(P.hp<=0)SDL_RenderDebugText(ren,W/2-60,H/2-40,"DOWN - press R");
  SDL_RenderDebugText(ren,W/2-4,H/2-4,"+");
  if(paused){SDL_SetRenderScale(ren,3,3);SDL_RenderDebugText(ren,92,55,title?"PROTOCOL ZERO":"    PAUSED");SDL_SetRenderScale(ren,1,1);
   SDL_RenderDebugText(ren,80,230,title?"ENTER/START: Bunker    2/Y: Arena    3/X: Vector    4/RB: Solari    5/Down: Crag    Q: quit":"ENTER: resume    B: bunker    M: menu    Q: quit");}
  if(paused&&title)SDL_RenderDebugTextFormat(ren,300,252,"Missions cleared: %d/4",__builtin_popcount(cleared));
  SDL_SetRenderDrawColor(ren,255,255,255,255);SDL_RenderDebugText(ren,W-40,10,useGpu?"GPU":"CPU");
  SDL_RenderPresent(ren);
  if(useGpu){gpuHud(hud);SDL_GPUCommandBuffer*cmd=SDL_AcquireGPUCommandBuffer(gdev);SDL_GPUTexture*sw=nullptr;Uint32 sww,swh;
   if(SDL_WaitAndAcquireGPUSwapchainTexture(cmd,win,&sw,&sww,&swh)&&sw)gpuDraw(cmd,sw,sww,swh);else SDL_Delay(16);
   SDL_SubmitGPUCommandBuffer(cmd);}
 }
 SDL_Quit();return 0;
}
