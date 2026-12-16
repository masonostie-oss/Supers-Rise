#pragma once
static void combat(float dt){
 shots.insert(shots.end(),shotQueue.begin(),shotQueue.end());shotQueue.clear();
 for(float&u:usage)u*=1-.1f*dt;if(!P.ground)usage[2]+=dt*2;
 if(hubMode)hubUpdate(dt);
 if(hero==1)vectorFire(dt);
 if(hero==3)crag(dt);
 clk+=dt;P.inv-=dt;P.atk-=dt;P.chain-=dt;P.parry-=dt;P.pcool-=dt;
 if(I.counter&&P.pcool<=0){P.parry=T.counterWin;P.pcool=T.counterWin+.25f;sfx(500,.05f,0);}
 if(hero==2&&I.slam&&heat>=50&&D.state==0){
  heat-=50;V c=P.p+V{0,1,0};
  for(auto&e:foes)if(e.hp>0&&len(mid(e)-c)<6){hurt(e,3,P.p,true);if(e.kind==4&&e.hp>0){e.st=3;e.t=2.5f;}}
  for(int i=0;i<40;i++){float a=i*.157f;sparks.push_back({P.p+V{0,.2f,0},{std::cos(a)*12,3,std::sin(a)*12},.55f,0xff7020,.16f});}
  shake=.6f;P.atk=.45f;P.combo=2;sfx(60,.5f,.7f);rumble(1,300);
 }
 bool carrying=false;for(auto&q:props)carrying|=q.st==1;
 if((hero==0||(hero==2&&D.state==0)||(hero==3&&!carrying))&&I.strike&&P.atk<=.08f){bool sol=hero==2;usage[0]+=1;
  P.combo=P.chain>0?(P.combo+1)%3:0;P.atk=sol?.45f:.25f;P.chain=sol?.9f:.6f;
  int n=nearestFoe(P.p+V{0,1,0},0,3.5f);V d{std::sin(C.yaw),0,-std::cos(C.yaw)};
  if(n>=0){d=norm({foes[n].p.x-P.p.x,0,foes[n].p.z-P.p.z});P.v.x=d.x*6;P.v.z=d.z*6;}
  P.yaw=std::atan2(d.x,-d.z);sfx(340,.06f,.8f);
  for(auto&e:foes){V to=mid(e)-(P.p+V{0,1,0});
   if(e.hp>0&&len(to)<(sol?3.4f:hero==3?2.9f:2.4f)&&dot(norm({to.x,0,to.z}),d)>(sol?-.1f:.3f)){
    bool grab=sol&&e.kind==4&&e.st==3;hitType=0; // grapple finisher on a stunned colossus
    if(hurt(e,grab?3.f:sol?(P.combo==2?3.f:1.5f):hero==3?(P.combo==2?3.f:2.f):(P.combo==2?2.f:1.f),P.p,(sol||hero==3)&&P.combo==2)&&sol){
     heat=std::min(100.f,heat+15);
     if(grab){P.v.y=9;P.ground=false;shake=.5f;rumble(1,300);}}}}
 }
 int busy=0;for(auto&e:foes)busy+=e.hp>0&&e.st==1;
 for(auto&e:foes){if(e.hp<=0)continue;
  e.flash-=dt;if(e.kind==3)continue;e.t-=dt;e.cd-=dt;V to{P.p.x-e.p.x,0,P.p.z-e.p.z};float dist=len(to);V d=norm(to),go{};
  if(e.st!=3){float want=std::atan2(d.x,-d.z),diff=std::remainder(want-e.yaw,6.2832f);
   e.yaw+=std::clamp(diff,-(e.kind==1?1.8f:6)*dt,(e.kind==1?1.8f:6)*dt);} // slow shields can be flanked
  if(e.st==0){
   if(e.kind==0)go=dist>10?d*4:dist<7?d*-4:V{-d.z*2,0,d.x*2};else if(dist>(e.kind==4?3.5f:1.8f))go=d*(e.kind==5?5.5f:e.kind==4?1.8f:e.kind==1?2.3f:4.5f);
   int ad=e.kind==5?adaptKind():-1;float rng=e.kind==0?16:e.kind==4?4.5f:e.kind==5?(ad==2&&P.p.y>1.2f?14:ad==3?9:2.4f):2.3f;
   if(e.cd<=0&&dist<rng&&busy<(wave<3?1:2)){e.st=1;e.t=e.kind==5?.5f:e.kind==4?1.2f:e.kind==1?.9f:.65f;e.atk=ad==2&&P.p.y>1.2f?2:ad==3?3:0;busy++;sfx(700,.07f,0);}
  }else if(e.st==1&&e.t<=0){
   e.st=2;e.t=.7f;e.cd=2;
   if(e.kind==5&&e.atk==2){for(float a:{-.25f,0.f,.25f}){V t=norm(P.p+V{0,1,0}-mid(e));float c=std::cos(a),s=std::sin(a);shots.push_back({mid(e),norm({t.x*c-t.z*s,t.y,t.x*s+t.z*c})*16,false});}sfx(500,.2f,.3f);}
   else if(e.kind==5&&e.atk==3){e.p=P.p-d*1.6f;e.p.y=0;burst(mid(e));dist=1.6f;sfx(300,.15f,.6f);} // blink strike
   if(e.kind==0)shots.push_back({mid(e),norm(P.p+V{0,1,0}-mid(e))*14,false});
   else if(e.atk!=2&&dist<(e.kind==4?5.5f:2.7f)&&std::fabs(P.p.y-e.p.y)<(e.kind==4?.6f:1.5f)){
    if(P.parry>0){e.st=3;e.t=e.kind==4?3:2;freeze=.12f;shake=.25f;burst(mid(e));sfx(1300,.2f,.1f);}
    else damage(e.kind==4?30:e.kind==1?22:e.kind==5?18:14);}
   if(e.kind==4){shake=.4f;sfx(50,.4f,.8f);for(int i=0;i<30;i++){float a=i*.21f;sparks.push_back({e.p+V{0,.2f,0},{std::cos(a)*11,2,std::sin(a)*11},.45f,0xb080d0,.14f});}}
  }else if(e.st>1&&e.t<=0)e.st=0;
  for(auto&o:foes)if(&o!=&e&&o.hp>0){V a{e.p.x-o.p.x,0,e.p.z-o.p.z};if(len(a)<1.1f)go=go+norm(a)*3;}
  V n=e.p+go*dt;
  auto clear=[](V q){for(auto&b:world)if(overlap(q,.45f,1.8f,b))return false;return true;};
  if(e.kind==0)e.p.y=2.4f+std::sin(clk*3+e.p.x)*.2f;
  {bool blocked=!clear(n); // slide along blocks, sidestep if stuck
   V a{n.x,e.p.y,e.p.z};if(clear(a))e.p=a;V c{e.p.x,e.p.y,n.z};if(clear(c))e.p=c;
   if(blocked){V q=e.p+V{-go.z,0,go.x}*dt;if(clear(q))e.p=q;}}
  e.p.x=std::clamp(e.p.x,1-mhx,mhx-1);e.p.z=std::clamp(e.p.z,1-mhz,mhz-1);e.walk+=len(go)*dt*2.5f;
 }
 for(auto&s:shots){s.p=s.p+s.v*dt;
  if(!s.mine&&len(s.p-(P.p+V{0,1,0}))<.8f){
   if(P.parry>0){s.mine=true;int n=nearestFoe(s.p,0,40);s.v=n>=0?norm(mid(foes[n])-s.p)*30:s.v*-2;sfx(1300,.15f,.1f);}
   else if(P.inv<=0){damage(8);s.p.y=-9;}}
  if(s.mine)for(auto&e:foes)if(e.hp>0&&len(mid(e)-s.p)<1){
   int st=e.st;float t=e.t,fz=freeze;hitType=1;hurt(e,s.dmg,s.p-s.v*.1f,s.pierce);
   if(!s.pierce&&e.hp>0){e.st=st;e.t=t;freeze=fz;} // bolts don't stun-lock or freeze the game
   s.p.y=-9;break;}
  for(auto&b:world)if(overlap(s.p,.1f,.1f,b))s.p.y=-9;}
 std::erase_if(shots,[](const Shot&s){return s.p.y<0||len(s.p)>50;});
 bool any=false;for(auto&e:foes)any|=e.hp>0;
 if(mission)missionStep(dt);
 else if(!hubMode&&!any&&D.state==0&&(waveT-=dt)<=0){
  waveT=2;wave++;P.hp=std::min(100.f,P.hp+25);foes.clear();shots.clear();
  int count=std::min(2+wave,12);
  for(int i=0;i<count;i++){int kind=hero==1&&wave==1?(i%2?2:0):wave==1?2:wave==2?(i%2?0:2):i%3;float a=i*6.2832f/count+wave;
   foes.push_back({kind,{std::cos(a)*16,kind?0.f:2.4f,std::sin(a)*16},kind==0?1.f:kind==1?3.f:2.f});}
  if(hero==3)cars();
  if(hero>=2&&wave%3==2)foes.push_back({4,{0,0,-12},14});
 }
}
