#pragma once
// ---------- Crag (heat doubles as his Pressure meter) ----------
struct Prop{V p,v;int st;bool car;};static std::vector<Prop> props; /* st 0 rest, 1 held, 2 thrown, 3 gone */
static float charge=0,wallT=1.2f;static bool pounding=false,onWall=false;
static void chunks(V at,Uint32 col,int n){
 for(int i=0;i<n;i++){float a=i*2.4f;sparks.push_back({at,{std::cos(a)*(2+i%5),(float)(3+i%6),std::sin(a)*(2+i%4)},1.8f,col,.12f+(i%3)*.06f});}
 if(sparks.size()>600)sparks.erase(sparks.begin(),sparks.end()-600);}
static void smash(V c,float r){
 if(mission)return;
 for(size_t i=4;i<world.size();){Box b=world[i];
  V q{std::clamp(c.x,b.lo.x,b.hi.x),std::clamp(c.y,b.lo.y,b.hi.y),std::clamp(c.z,b.lo.z,b.hi.z)};
  if(len(c-q)<r){chunks((b.lo+b.hi)*.5f,b.col,30);world.erase(world.begin()+i);shake=.5f;sfx(70,.4f,.9f);}else i++;}
}
static void cars(){
 std::erase_if(props,[](const Prop&q){return q.car&&q.st==0;});
 for(V p:{V{-10,0,8},V{11,0,0},V{-3,0,-14}})props.push_back({p,{},0,true});
}
static void crag(float dt){
 heat=std::clamp(heat+(len({P.v.x,0,P.v.z})>4?18:-6)*dt,0.f,100.f);
 int held=-1;for(int i=0;i<(int)props.size();i++)if(props[i].st==1)held=i;
 if(I.thr&&P.atk<=0){
  if(held>=0){V f=fwd();props[held].v=norm({f.x,f.y+.28f,f.z})*(26+heat*.1f);usage[1]+=1;props[held].st=2;P.yaw=C.yaw;sfx(200,.2f,.6f);}
  else{int n=-1;float best=3.5f;for(int i=0;i<(int)props.size();i++)if(props[i].st==0&&len(props[i].p-P.p)<best){best=len(props[i].p-P.p);n=i;}
   if(n>=0)props[n].st=1;else{props.push_back({P.p,{},1,false});chunks(P.p,0x4a4e58,10);}
   sfx(120,.15f,.8f);}
  P.atk=.25f;
 }
 for(auto&q:props){
  if(q.st==1)q.p=P.p+V{0,2.9f,0};
  if(q.st!=2)continue;
  q.p=q.p+q.v*dt;q.v.y-=18*dt;bool hit=q.p.y<.3f;
  for(auto&b:world)hit|=overlap(q.p,.5f,.5f,b);
  for(auto&e:foes)hit|=e.hp>0&&len(mid(e)-q.p)<(q.car?1.9f:1.3f);
  if(!hit)continue;
  float r=q.car?4.5f:2.8f;for(auto&e:foes)if(e.hp>0&&len(mid(e)-q.p)<r){hitType=1;hurt(e,q.car?4.f:2.f,q.p,true);}
  smash(q.p,q.car?2.5f:1.2f);chunks(q.p,q.car?0xb8503c:0x6a6e78,q.car?30:14);shake=.4f;sfx(60,.35f,.8f);q.st=3;
 }
 std::erase_if(props,[](const Prop&q){return q.st==3;});
 if(I.slam&&!P.ground&&!pounding){pounding=true;P.v.y=-32;}
 if(pounding&&P.ground){pounding=false;float r=4+heat*.04f;
  for(auto&e:foes)if(e.hp>0&&len(e.p-P.p)<r){hurt(e,3,P.p,true);if(e.kind==4&&e.hp>0){e.st=3;e.t=2.5f;}}
  smash(P.p,r*.6f);for(int i=0;i<40;i++){float a=i*.157f;sparks.push_back({P.p+V{0,.2f,0},{std::cos(a)*r*2.5f,3,std::sin(a)*r*2.5f},.5f,0xc0a880,.18f});}
  heat*=.5f;shake=.7f;sfx(45,.5f,.8f);rumble(1,300);}
}
