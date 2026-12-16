#pragma once
static void flight(float dt){
 bool air=!P.ground,jet=air&&I.boost&&fuel>0;float drain=power==2?.5f:1;
 jetK=std::clamp(jetK+(jet?dt/.35f:-dt*4),0.f,1.f); // hover-to-jet eases in over 0.35 s
 if(jet){P.v=P.v+(fwd()*(power==2?30.f:22.f)-P.v)*std::min(1.f,jetK*jetK*8*dt);fuel-=30*drain*dt;}
 else if(air&&I.held&&fuel>0){P.v.y+=(6-P.v.y)*std::min(1.f,6*dt);fuel-=20*drain*dt;}
 else{P.v.y-=T.gravity*(air&&fuel>0?.35f:1)*dt;if(air&&fuel>0)P.v.y=std::max(P.v.y,-6.f);}
 if(P.ground)fuel=std::min(100.f,fuel+60*dt);
 P.p.x=std::clamp(P.p.x,-(mhx-.6f),mhx-.6f);P.p.z=std::clamp(P.p.z,-(mhz-.6f),mhz-.6f);
 if(P.p.y>14){P.p.y=14;P.v.y=std::min(P.v.y,0.f);}
}
static void step(float dt){
 if(P.hp<=0)return;
 if(freeze>0){freeze-=dt;return;} // hit-stop: presses stay latched
 combat(dt);
 V f{std::sin(C.yaw),0,-std::cos(C.yaw)},r{std::cos(C.yaw),0,std::sin(C.yaw)};
 V wish=f*I.mz+r*I.mx; if(len(wish)>1)wish=norm(wish);
 P.coyote=P.ground?T.coyote:P.coyote-dt; P.buf=I.jump?T.buffer:P.buf-dt; P.cool-=dt;
 if(I.dodge&&P.cool<=0&&(hero!=1||P.ground)&&(hero!=2||P.atk<=0)){V d=len(wish)>.1f?norm(wish):f;P.v={d.x*T.dodgeSpeed,std::max(P.v.y,0.f),d.z*T.dodgeSpeed};
  usage[3]+=1.5f;P.dodge=T.dodgeTime;P.inv=std::max(P.inv,T.iframes);P.cool=T.dodgeTime+T.dodgeCool;}
 if(hero==3){
  if(P.coyote>0&&(I.held||I.jump))charge+=dt*(1+heat/100);
  if(charge>0&&!I.held){float k=std::min(charge/.8f,1.f);P.v.y=T.jump+14*k;P.v.x+=f.x*10*k;P.v.z+=f.z*10*k;
   charge=0;P.coyote=0;P.ground=false;shake=.25f*k;sfx(90,.2f,.7f);}
  if(P.coyote<=0)charge=0;
 }
 if(hero!=3&&P.buf>0&&P.coyote>0){P.v.y=T.jump;P.buf=P.coyote=0;P.dodge=0;P.ground=false;} // jump cancels dodge, keeps speed
 if(P.dodge>0)P.dodge-=dt;
 else{
  V h{P.v.x,0,P.v.z};float s=len(h);
  if(!P.ground&&s>T.run){ // momentum: excess air speed bleeds slowly, steerable
   V n=norm(h+wish*(T.airAccel*dt));s=std::max(T.run,s-3*dt);h=n*s;}
  else{V d=wish*T.run-h;float m=(P.ground?T.accel:T.airAccel)*dt;h=h+(len(d)>m?norm(d)*m:d);}
  P.v.x=h.x;P.v.z=h.z;
 }
 if(hero==1)flight(dt);
 else{float g=T.gravity; if(P.v.y>0&&!I.held&&hero!=3)g*=2; // short hop on early release
  P.v.y-=g*dt;}
 bool was=P.ground;P.ground=false;onWall=false;
 for(int a=0;a<3;a++){
  float V::*m=a==0?&V::y:a==1?&V::x:&V::z; P.p.*m+=P.v.*m*dt;
  for(auto&b:world) if(overlap(P.p,.4f,1.8f,b)){
   float up=b.hi.y-P.p.y;
   if(a&&up<=1.4f&&(was||P.v.y<2)&&len(wish)>.1f){P.v.y=std::sqrt(2*T.gravity*(I.held||hero==3?1:2)*(up+.25f));P.p.*m-=P.v.*m*dt;continue;} // vault
   if(a==0){bool land=P.v.y<0;P.p.y=land?b.hi.y:b.lo.y-1.8f;P.ground|=land;P.v.y=0;}
   else{P.p.*m=P.v.*m>0?b.lo.*m-.4f:b.hi.*m+.4f;P.v.*m=0;onWall=true;}
  }
 }
 if(P.p.y<=0){P.p.y=0;P.v.y=0;P.ground=true;}
 if(mission)P.p.z=std::max(P.p.z,gateLimit()); // closed gates can't be flown or jumped over
 if(hero==3){
  if(std::fabs(P.p.x)>mhx-.6f||std::fabs(P.p.z)>mhz-.6f)onWall=true;
  P.p.x=std::clamp(P.p.x,-(mhx-.6f),mhx-.6f);P.p.z=std::clamp(P.p.z,-(mhz-.6f),mhz-.6f);
  if(P.ground)wallT=1.2f;
  else if(onWall&&!pounding&&len(wish)>.1f&&wallT>0){P.v.y=std::max(P.v.y,9.f);wallT-=dt;}
 }
 if(len(wish)>.1f)P.yaw=std::atan2(wish.x,-wish.z);

 V hand=P.p+V{0,1.3f,0};
 if((hero==0||hero==2)&&I.thr&&D.state==0){
  V aim=fwd();aim=norm({aim.x,aim.y+.22f,aim.z}); // soft lock: snap to a dummy near the crosshair
  float bd=.95f;for(auto&d:foes){V to=norm(mid(d)-hand);float c=dot(to,aim);if(d.hp>0&&c>bd){bd=c;aim=to;}}
  usage[1]+=1;D={1,hand,aim*T.discSpeed,0,0,0,0};P.yaw=C.yaw;
 }
 if(I.recall&&D.state==1){D.state=2;if(hero==2)D.mask=0;}
 if(D.state){
  D.t+=dt;if(D.t>(hero==2?5.f:2.5f)){if(hero==2&&D.state==1)D.mask=0;D.state=2;}
  if(D.state==2){D.v=norm(hand-D.p)*(T.discSpeed*1.2f);if(len(hand-D.p)<1.2f){D.state=0;best=std::max(best,D.hits);}}
  if(D.state){
   for(int a=0;a<3;a++){
    float V::*m=a==0?&V::x:a==1?&V::y:&V::z; D.p.*m+=D.v.*m*dt;
    if(D.state==1){bool hit=a==1&&D.p.y<.15f;for(auto&b:world)hit|=overlap(D.p,.2f,.1f,b);
     if(hit){D.p.*m-=D.v.*m*dt;if(hero==2)D.v={};else{D.v.*m*=-1;if(++D.bounces>T.bounces)D.state=2;}}} // Solari's blade sticks
   }
   for(int i=0;i<(int)foes.size()&&i<32;i++)if(!(D.mask&(1u<<i))&&foes[i].hp>0&&len(mid(foes[i])-D.p)<1.1f){
    D.mask|=1u<<i;C.fov+=4;
    hitType=1;
    if(!hurt(foes[i],hero==2?2.f:1.f,D.p-D.v*.1f,D.bounces>0||D.hits>0||(hero==2&&D.state==2))){D.state=2;continue;}
    if(hero==2)heat=std::min(100.f,heat+10);
    D.hits++;
    if(D.state==1&&hero==0){int n=nearestFoe(D.p,D.mask,T.seek);if(n>=0)D.v=norm(mid(foes[n])-D.p)*T.discSpeed;else D.state=2;}
   }
  }
 }
 I.jump=I.dodge=I.thr=I.recall=I.strike=I.counter=I.slam=false;
}

