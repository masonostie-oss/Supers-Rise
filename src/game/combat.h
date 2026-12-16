#pragma once
static int nearestFoe(V from,unsigned mask,float range){
 int r=-1;for(int i=0;i<(int)foes.size()&&i<32;i++){float d=len(mid(foes[i])-from);
  if(!(mask&(1u<<i))&&foes[i].hp>0&&d<range){range=d;r=i;}}return r;}
// shields block the front unless stunned or the disc has already bounced or chained
static float usage[4]={0,0,0,0}; // recent habits: melee, ranged, aerial, evasion
static std::vector<Shot> shotQueue; // shots made while shots are being iterated
static int hitType=-1;           // set just before hurt(): 0 melee, 1 ranged
static int adaptKind(){float t=usage[0]+usage[1]+usage[2]+usage[3];if(t<5)return -1;int a=0;for(int i=1;i<4;i++)if(usage[i]>usage[a])a=i;return usage[a]/t>.4f?a:-1;}
static bool hurt(Foe&e,float dmg,V from,bool trick){
 int ht=hitType;hitType=-1;
 if(e.kind==5&&e.st!=3&&ht>=0&&ht==adaptKind()){ // Ruin has learned this habit
  burst(mid(e));sfx(1000,.1f,.3f);
  if(ht==0){e.st=1;e.t=.3f;e.atk=0;}else shotQueue.push_back({mid(e),norm(P.p+V{0,1,0}-mid(e))*18,false});
  return false;}
 V face{std::sin(e.yaw),0,-std::cos(e.yaw)};
 if(e.kind==1&&e.st!=3&&!trick&&dot(face,norm(from-e.p))>.3f){burst(mid(e)+face*.6f);sfx(900,.08f,.2f);return false;}
 e.hp-=e.st==3?dmg*2:dmg;e.flash=.12f;if(e.st!=3&&e.kind!=4){e.st=2;e.t=.25f;}
 burst(mid(e));sfx(e.hp>0?220:110,.12f,.6f);freeze=e.hp>0?T.hitstop:T.hitstop*2;shake=.15f;rumble(.4f,90);
 if(e.hp<=0){for(int i=0;i<14;i++){float a=i*2.4f;sparks.push_back({mid(e),{std::cos(a)*(2+i%3),(float)(2+i%5),std::sin(a)*(2+i%4)},1.6f,foeColor(e.kind),.13f});}rumble(.8f,160);}
 return true;}
static void damage(float d){
 if(P.inv>0||P.hp<=0)return;
 if(hero==1){if(power==1)d*=.5f;if(P.ground)d*=1.3f;} // shields help; grounded Vector is fragile
 P.hp-=d;P.inv=.5f;shake=.3f;sfx(80,.25f,.5f);rumble(1,250);}
