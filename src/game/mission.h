#pragma once
// ---------- Missions are text files. The built-in copy is written out if mission1.txt is missing ----------
#include <string>
#include <fstream>
#include <sstream>
static const char*mission1=R"(# Edit, save, then press R in game to reload.
# box x0 y0 z0 x1 y1 z1         solid block
# gate N x0 y0 z0 x1 y1 z1      blocks every hero (even fliers) until step N (first step is 0)
# step, then: goal, radio, start x z, spawn kind x z [y], and one of: reach x y z | clear | relays
# kinds: drone shield striker relay colossus.  end = mission complete
box -20 0 11 20 1.1 12
box -20 0 6 -2.5 6 7
box 2.5 0 6 20 6 7
box -20 0 -7 -2.5 6 -6
box 2.5 0 -7 20 6 -6
box -7 0 -2 -4 1.1 0
box 4 0 1 7 1.1 3
box -12 0 -15 -9 2 -12
box 9 0 -15 12 2 -12
gate 1 -2.5 0 6 2.5 6 7
gate 2 -2.5 0 -7 2.5 6 -6

step
goal Reach the gate
radio VECTOR: Syndicate yard ahead. Get over the barrier and reach the gate.
start 0 16
reach 0 0 9

step
goal Defeat the guards
radio SOLARI: Guards incoming. Hit them, and counter on the white flash.
start 0 8
spawn striker -10 0
spawn striker 10 -2
spawn striker 0 -3
clear

step
goal Destroy the 3 relays
radio VECTOR: Three relays are feeding their drones. Take them out.
start 0 -3
spawn relay -10.5 -13.5 2
spawn relay 10.5 -13.5 2
spawn relay 0 -18
spawn drone -5 -16
spawn drone 6 -10
relays

step
goal Survive the ambush
radio CRAG: Those drones moved as ONE. Somebody else is flying them.
start 0 -9
spawn shield 0 -17
spawn striker -14 -10
spawn striker 14 -10
spawn drone -8 -18
spawn drone 8 -18
clear

step
goal Reach extraction
radio BASTION: Yard's clear. Falling back to extraction.
start 0 -9
spawn drone -12 0
spawn drone 12 0
reach 0 0 16

end
goal MISSION COMPLETE
radio VECTOR: ...I know that flight pattern. We'll talk later.
)";
struct Spawn{int kind;float x,z,y;};
struct Step{std::string goal,radio;int win=1;V to;float sx=0,sz=16,chase=0;std::vector<Spawn>spawns;}; // win 0 reach 1 clear 2 relays 3 done
struct Gate{int until;Box b;};
static std::vector<Step>steps;static std::vector<Box>solids;static std::vector<Gate>gates;
static int cleared=0,outfit[4]={0,0,0,0};static float bestT[4]={0,0,0,0};static bool hubMode=false,launchReq=false;
static void saveGame();static void hubSetup();
static int badLines=0,pick=0,level=0;static float holdT=0,wallZ=0,chaseSpd=0;
static const char*heroName[]={"Bastion","Vector","Solari","Crag"};
static void parse(const std::string&text){
 steps.clear();solids.clear();gates.clear();badLines=0;mhx=mhz=20;
 std::istringstream in(text);std::string line;
 while(std::getline(in,line)){
  if(!line.empty()&&line.back()=='\r')line.pop_back();
  std::istringstream l(line);std::string k,rest;if(!(l>>k)||k[0]=='#')continue;
  bool ok=true,have=!steps.empty();V a,b;int n=0;
  auto readBox=[&]{return (bool)(l>>a.x>>a.y>>a.z>>b.x>>b.y>>b.z);};
  if(k=="box"){if((ok=readBox())){Uint32 c=b.y>=5?0x5d6472u:0x7a7f8au;l>>std::hex>>c;solids.push_back({a,b,c});}}
  else if(k=="gate"){if((ok=(l>>n)&&readBox()))gates.push_back({n,{a,b,0xb0563au}});}
  else if(k=="arena")ok=(bool)(l>>mhx>>mhz);
  else if(k=="step"||k=="end"){steps.push_back({});if(k=="end")steps.back().win=3;}
  else if(!have)ok=false;
  else if(k=="goal"||k=="radio"){std::getline(l>>std::ws,rest);(k=="goal"?steps.back().goal:steps.back().radio)=rest;}
  else if(k=="start")ok=(bool)(l>>steps.back().sx>>steps.back().sz);
  else if(k=="reach"){steps.back().win=0;V&t=steps.back().to;ok=(bool)(l>>t.x>>t.y>>t.z);}
  else if(k=="hold"){steps.back().win=4;V&t=steps.back().to;ok=(bool)(l>>t.x>>t.y>>t.z);}
  else if(k=="chase")ok=(bool)(l>>steps.back().chase);
  else if(k=="clear")steps.back().win=1;
  else if(k=="relays")steps.back().win=2;
  else if(k=="spawn"){const char*kinds[]={"drone","shield","striker","relay","colossus","ruin"};Spawn s{-1,0,0,0};
   ok=(bool)(l>>rest>>s.x>>s.z);if(!(l>>s.y))s.y=0;for(int i=0;i<6;i++)if(rest==kinds[i])s.kind=i;
   ok=ok&&s.kind>=0;if(ok)steps.back().spawns.push_back(s);}
  else ok=false;
  if(!ok)badLines++;
 }
 if(!steps.empty()&&steps.back().win!=3){steps.push_back({});steps.back().win=3;steps.back().goal="MISSION COMPLETE";}
}
static const char*mission2=R"(# Mission 2: Stolen Fire.  hold x y z = stay within 5 m for 15 seconds
box -20 0 -5 -3 6 -4
box 3 0 -5 20 6 -4
box -11 0 4 -8 1.1 7
box 8 0 4 11 1.1 7
box -5 0 -20 -3 4 -17 c4622a
box 3 0 -20 5 4 -17 c4622a
box -3 3 -20 3 5 -18 ffb040
gate 2 -3 0 -5 3 6 -4

step
goal Reach the foundry gate
radio VECTOR: Drone signal ends here. Somebody is building more.
start 0 16
reach 0 0 3

step
goal Break the foundry guard
radio BASTION: Shields up front. Get behind them.
start 0 3
spawn shield -5 0
spawn shield 5 0
spawn striker 0 -2
spawn drone 0 2
clear

step
goal Destroy the 3 cooling cores
radio SOLARI: That glow is my order's fire. Stolen.
start 0 0
spawn relay -12 -10
spawn relay 12 -10
spawn relay 0 -15
spawn drone -8 -12
spawn drone 8 -12
relays

step
goal Bring down the foundry colossus
radio CRAG: Big one's waking up. Stun it, then hit hard.
start 0 -7
spawn colossus 0 -13
clear

step
goal Hold the core and vent the fire
radio SOLARI: Keep me covered. I can call it home.
start 0 -9
spawn striker -15 -14
spawn striker 15 -14
spawn drone -12 -18
spawn drone 12 -18
hold 0 0 -14

end
goal MISSION COMPLETE
radio SOLARI: This was one forge. The fire runs to many more.
)";
static const char*mission3=R"(# Mission 3: Blackout, across a long city street.  arena hx hz = half-size of the playfield.
# chase S = a blackout front advances (S>0 northward) and hurts anyone behind it
arena 24 90
box -24 0 30 -8 1.1 31
box 8 0 30 24 1.1 31
box -6 0 8 6 1.1 9
box -24 0 -12 -6 1.1 -11
box 6 0 -12 24 1.1 -11
box -24 0 -32 -4 1.1 -31
box -8 3 -2 -4 7 2 4a3d66
box 4 3 -22 8 7 -18 4a3d66
box -3 0 -50 3 3 -46 4a3d66

step
goal Outrun the blackout front
radio VECTOR: Grid's down! Archon is dropping its fabricators on the skyline. Move!
start 0 40
chase 2
spawn striker -8 22
spawn striker 8 16
spawn striker 0 12
reach 0 0 6

step
goal Cut through the ambush
radio BASTION: The front is right behind us. Do not stop.
chase 2
spawn shield 0 -6
spawn drone -9 -4
spawn drone 9 -4
spawn striker -12 -14
spawn striker 12 -16
reach 0 0 -30

step
goal Double back to the rooftop exit
radio CRAG: Whole city's coming apart. Keep climbing!
chase -2.2
spawn striker 10 -40
spawn striker -10 -12
spawn drone 0 8
spawn drone 12 24
spawn shield 0 30
reach 0 0 42

end
goal MISSION COMPLETE
radio SOLARI: Vector. Who did you build that core for?  VECTOR: ...Not here. Not now.
)";
static const char*mission4=R"(# Mission 4: Flooded Line.  Ruin learns your habits (melee, ranged, aerial, evasion): vary your play.
arena 14 60
box -14 0 36 -4 1.1 37
box 4 0 36 14 1.1 37
box -4 0 12 4 1.1 13
box -14 0 -6 -5 1.1 -5
box 5 0 -6 14 1.1 -5
box -9 0 24 -6 4 27 4a5260
box 6 0 -22 9 4 -19 4a5260
box -3 0 -45 3 4 -41 4a5260

step
goal Advance down the tunnel
radio VECTOR: Transit line, flooded and dark. Archon's drones nest here.
start 0 50
spawn striker -6 40
spawn striker 6 32
spawn drone 0 28
reach 0 0 8

step
goal Clear the maintenance crew
radio SOLARI: Shields up front. Get behind them.
start 0 8
spawn shield -6 -4
spawn shield 6 -4
spawn striker 0 -10
spawn drone 0 -8
clear

step
goal Survive Ruin
radio RUIN: You fight the same way every time. Let me show you where it ends.
start 0 -12
spawn ruin 0 -34
clear

end
goal MISSION COMPLETE
radio BASTION: He learned us in minutes. Next time we vary it.
)";
static void load(){
 const char*built=level==0?mission1:level==1?mission2:level==2?mission3:mission4;char name[16];snprintf(name,16,"mission%d.txt",level+1);
 std::ifstream f(name);
 if(!f){std::ofstream(name)<<built;parse(built);return;}
 std::stringstream b;b<<f.rdbuf();parse(b.str());
 if(steps.size()<2){parse(built);badLines=1;}
}
static bool done(){return mission&&steps[phase].win==3;}
static bool beaconOn(){return mission&&(steps[phase].win==0||steps[phase].win==4);}
static V beacon(){return steps[phase].to;}
static float gateLimit(){float m=-mhz;for(auto&g:gates)if(phase<g.until)m=std::max(m,g.b.hi.z+.4f);return m;}
static void enter(int ph){
 phase=ph;if(steps[ph].win==3){cleared|=1<<level;if(bestT[level]<=0||mtime<bestT[level])bestT[level]=mtime;saveGame();}
 holdT=0;chaseSpd=steps[ph].chase;wallZ=P.p.z+(chaseSpd>0?7:-7);foes.clear();shots.clear();D=Disc{};
 world=walls();
 world.insert(world.end(),solids.begin(),solids.end());
 for(auto&g:gates)if(ph<g.until)world.push_back(g.b);
 const float hp[]={1,3,2,1,14,20};
 for(auto&s:steps[ph].spawns)foes.push_back({s.kind,{s.x,s.kind==0?2.4f:s.y,s.z},hp[s.kind]});
 sfx(600,.15f,0);
}
static void restart(){
 props.clear();charge=0;pounding=false;if(hero==3)cars();
 heat=0;bs=1;fuel=100;power=0;jetK=0;lockId=-1;
 usage[0]=usage[1]=usage[2]=usage[3]=0;P=Player{};D=Disc{};C=Cam{};foes.clear();shots.clear();shotQueue.clear();sparks.clear();freeze=0;
 if(hubMode){hubSetup();return;}
 if(!mission){mhx=mhz=20;world=arena;wave=0;waveT=1.5f;return;}
 load();phase=std::min(phase,(int)steps.size()-1);
 if(phase==0)mtime=0;
 P.p={steps[phase].sx,0,steps[phase].sz};enter(phase);
}
static void missionStep(float dt){
 const Step&s=steps[phase];if(s.win==3)return;mtime+=dt;
 bool clear=true;int relays=0;for(auto&e:foes){clear&=e.hp<=0;relays+=e.kind==3&&e.hp>0;}
 if(chaseSpd!=0){wallZ-=chaseSpd*dt;if((chaseSpd>0?P.p.z>wallZ:P.p.z<wallZ)&&P.inv<=0)damage(10);}
 if(s.win==4&&len(P.p-s.to)<5)holdT+=dt;
 bool won=s.win==4?holdT>15:s.win==0?len(P.p-s.to)<2.2f:s.win==1?clear:relays==0;
 if(won){P.hp=std::min(100.f,P.hp+35);enter(phase+1);}
}
