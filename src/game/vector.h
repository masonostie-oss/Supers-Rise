#pragma once
static void vectorFire(float dt){
 V from=P.p+V{0,1.35f,0},aim=norm(P.p+V{0,1.7f,0}+fwd()*20-from);lockId=-1;float best=.93f;
 for(int i=0;i<(int)foes.size();i++){V to=norm(mid(foes[i])-from);float c=dot(to,fwd());if(foes[i].hp>0&&c>best){best=c;lockId=i;}}
 if(lockId>=0)aim=norm(mid(foes[lockId])-from);
 fireCd-=dt;if(power==1&&P.hp>0)P.hp=std::min(100.f,P.hp+3*dt);
 if(I.fire&&fireCd<=0){fireCd=power==0?.11f:.2f;usage[1]+=.3f;shots.push_back({from,aim*45,true,power==0?.8f:.5f,false});P.yaw=C.yaw;sfx(950,.05f,.1f);}
}
