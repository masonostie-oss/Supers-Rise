#pragma once
// ---------- world ----------
struct Box{V lo,hi;Uint32 col;};
static std::vector<Box> world={
 {{-21,0,-21},{21,6,-20},0x565b66},{{-21,0,20},{21,6,21},0x565b66},{{-21,0,-20},{-20,6,20},0x626773},{{20,0,-20},{21,6,20},0x626773},
 {{-8,0,-6},{-4,1.1f,-4},0x8a8f99},{{5,0,3},{9,1.1f,5},0x8a8f99},{{-3,0,8},{3,2.4f,11},0x7a7f8a},
 {{10,0,-12},{13,4,-9},0x6d727d},{{-13,0,4},{-11,3,6},0x6d727d}};
// kind: 0 drone, 1 shield, 2 striker.  st: 0 move, 1 windup, 2 recover, 3 stunned
struct Foe{int kind;V p;float hp,yaw=0,t=0,cd=1.5f,flash=0,walk=0;int st=0,atk=0;};
static std::vector<Foe> foes;static int wave=0;static float waveT=1.5f,shake=0,clk=0;
struct Shot{V p,v;bool mine;float dmg=2;bool pierce=true;};static std::vector<Shot> shots;
struct Spark{V p,v;float life;Uint32 col=0xffe080;float size=.05f;};static std::vector<Spark> sparks;
static V mid(const Foe&e){return e.p+V{0,e.kind==4?1.8f:1.f,0};} // kind 3 relay, 4 colossus
static SDL_AudioStream*snd;static SDL_Gamepad*pad;
static void rumble(float k,int ms){if(pad)SDL_RumbleGamepad(pad,(Uint16)(k*65535),(Uint16)(k*40000),ms);}
static Uint32 foeColor(int k){return k==5?0x2b2f3a:k==4?0x7a4a8a:k==3?0x40c8ff:k==1?0x4f8a5b:k==2?0xc0503c:0xb8862e;}
static void sfx(float hz,float dur,float noise){ // synthesized, no audio files
 if(!snd)return;std::vector<float>b((size_t)(dur*22050));unsigned r=1;float ph=0;
 for(size_t i=0;i<b.size();i++){r=r*1103515245+12345;float env=1-(float)i/b.size();ph+=hz*env/22050;
  b[i]=.18f*env*((std::fmod(ph,1.f)<.5f?1:-1)*(1-noise)+((r>>16&255)/128.f-1)*noise);}
 SDL_ClearAudioStream(snd);SDL_PutAudioStreamData(snd,b.data(),(int)(b.size()*4));}
static void burst(V at){for(int i=0;i<10;i++){float a=i*2.4f+clk;sparks.push_back({at,{std::cos(a)*5,(i%4)*1.5f+1,std::sin(a)*5},.35f});}}
static const std::vector<Box> arena=world;
static float mhx=20,mhz=20; // half-size of the playfield; missions can change it
static std::vector<Box> walls(){float x=mhx,z=mhz;return {{{-x-1,0,-z-1},{x+1,6,-z},0x565b66},{{-x-1,0,z},{x+1,6,z+1},0x565b66},{{-x-1,0,-z},{-x,6,z},0x626773},{{x,0,-z},{x+1,6,z},0x626773}};}
static int hero=0,power=0,lockId=-1;static float heat=0,bs=1,fuel=100,jetK=0,fireCd=0;
static bool mission=true;static int phase=0;static float mtime=0;
static bool overlap(V p,float r,float h,const Box&b){
 return p.x+r>b.lo.x&&p.x-r<b.hi.x&&p.y+h>b.lo.y&&p.y<b.hi.y&&p.z+r>b.lo.z&&p.z-r<b.hi.z;}

struct Player{V p{0,0,6},v;float yaw=0,coyote=0,buf=0,dodge=0,cool=0;bool ground=true;float hp=100,inv=0,atk=0,chain=0,parry=0,pcool=0,walk=0;int combo=0;} P;
struct Disc{int state=0;V p,v;int bounces=0,hits=0;unsigned mask=0;float t=0;} D; // 0 held 1 out 2 returning
struct Cam{float yaw=0,pitch=-.22f,fov=75;} C;
struct In{float mx=0,mz=0;bool jump=0,held=0,dodge=0,thr=0,recall=0,strike=0,counter=0,boost=0,fire=0,slam=0;} I;
static float freeze=0; static int best=0;

static V fwd(){return {std::sin(C.yaw)*std::cos(C.pitch),std::sin(C.pitch),-std::cos(C.yaw)*std::cos(C.pitch)};}

