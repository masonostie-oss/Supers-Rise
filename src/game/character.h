#pragma once
// ---------- Characters: rounded low-poly meshes on a posed skeleton, all generated in code ----------
struct Rig{V o;float yaw,roll,s;};static Rig rig;static float adt=.016f;static float thrust=0;
struct Pose{float leg[2],knee[2],arm[2],elb[2],spread[2],lean,twist,crouch,bob;};
struct Look{Uint32 skin,hair,top,legs,boot,trim;float bulk;int kind;}; // kind 0-3 heroes, 4 machine
static V cross(V a,V b){return {a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x};}
static V toWorld(V v){
 if(rig.roll!=0){float c=std::cos(rig.roll),n=std::sin(rig.roll),y=v.y-.8f;v={v.x,.8f+y*c+v.z*n,v.z*c-y*n};}
 float c=std::cos(rig.yaw),n=std::sin(rig.yaw);return rig.o+V{v.x*c-v.z*n,v.y,v.x*n+v.z*c}*rig.s;}
static void loft(V A,V B,const float*at,const float*r,int m,float depth,Uint32 col){
 V d=B-A,ax=norm(d),u=norm(cross(std::fabs(ax.z)>.9f?V{0,1,0}:V{0,0,1},ax)),w=cross(ax,u);
 const int S=10;
 for(int i=0;i+1<m;i++){V c0=A+d*at[i],c1=A+d*at[i+1],mid=toWorld((c0+c1)*.5f);
  for(int j=0;j<S;j++){V p[4],q[4];
   for(int k=0;k<4;k++){float t=(j+(k==1||k==2))*6.28318f/S;V dir=u*std::cos(t)+w*(std::sin(t)*depth);
    V c=k<2?c0:c1;float rr=k<2?r[i]:r[i+1];p[k]=toWorld(c+dir*rr);if(ink)q[k]=toWorld(c+dir*(rr+.022f));}
   V fc=(p[0]+p[1]+p[2]+p[3])*.25f,n=norm(cross(p[2]-p[0],p[3]-p[1]));if(dot(n,fc-mid)<0)n=n*-1;
   quad(p[0],p[1],p[2],p[3],cel(col,n));
   if(ink&&dot(n,fc-eye)>0)quad(q[0],q[1],q[2],q[3],0xff2a1f26);}}
}
static void limb(V a,V b,float ra,float rb,Uint32 col,float depth=1){
 float L=std::max(.01f,len(b-a));const float at[]={-ra*.8f/L,-ra*.55f/L,0,1,1+rb*.55f/L,1+rb*.8f/L},r[]={0,ra*.7f,ra,rb,rb*.7f,0};
 loft(a,b,at,r,6,depth,col);}
static void ball(V c,float rx,float ry,float rz,Uint32 col){
 const float at[]={0,.15f,.5f,.85f,1},r[]={0,rx*.72f,rx,rx*.72f,0};loft(c-V{0,ry,0},c+V{0,ry,0},at,r,5,rz/rx,col);}
static void cloth(V a,float length,float sway,float w,Uint32 col){ // waving strip
 V prev=a;for(int i=1;i<=4;i++){float t=i/4.f;
  V p=a+V{std::sin(clk*7+i)*sway*.07f*t,-length*t*(1-sway*.6f),length*t*sway+.06f*t};
  float w0=w*(1-.1f*(i-1)),w1=w*(1-.1f*i);
  quad(toWorld(prev-V{w0,0,0}),toWorld(prev+V{w0,0,0}),toWorld(p+V{w1,0,0}),toWorld(p-V{w1,0,0}),cel(col,{0,i%2?.2f:.9f,.3f}));prev=p;}
}
static V dirOf(float pitch,float spread,float side){return {side*std::sin(spread),-std::cos(pitch)*std::cos(spread),-std::sin(pitch)*std::cos(spread)};}
static void blend(Pose&d,const Pose&base,Pose&p,float rate){
 const float*b=(const float*)&base;float*t=(float*)&p,*c=(float*)&d;
 for(size_t i=0;i<sizeof(Pose)/4;i++){c[i]+=((t[i]-b[i])-c[i])*std::min(1.f,rate*adt);t[i]=b[i]+c[i];}}
static Pose walkPose(float walk,float speed,bool air,float seed){
 Pose p{};float a=std::min(speed/9,1.f);
 for(int i=0;i<2;i++){float t=walk+i*3.14159f;p.leg[i]=std::sin(t)*.85f*a;p.knee[i]=.08f+std::max(0.f,std::cos(t))*1.5f*a;
  p.arm[i]=-std::sin(t)*.9f*a;p.elb[i]=.3f+a*.9f;p.spread[i]=.14f;}
 p.lean=.3f*a;p.bob=std::fabs(std::cos(walk))*.07f*a+std::sin(clk*2+seed)*.012f;
 if(air){p.leg[0]=.9f;p.knee[0]=1.5f;p.leg[1]=.05f;p.knee[1]=.5f;p.arm[0]=.6f;p.arm[1]=-.4f;p.spread[0]=p.spread[1]=.8f;p.lean=.12f;}
 return p;
}
// draws the body; returns both hand positions so weapons follow the animation
static void person(Pose p,const Look&k,float sway,V hand[2]){
 float b=k.bulk;bool machine=k.kind==4;
 for(int i=0;i<2;i++){p.leg[i]+=p.crouch*1.4f;p.knee[i]+=p.crouch*2.7f;}
 V hip{0,.92f+p.bob-p.crouch*.4f,0},up{0,std::cos(p.lean),-std::sin(p.lean)},waist=hip+up*.18f,chest=hip+up*.48f,neck=hip+up*.66f,head=hip+up*.86f;
 limb(hip,waist,.17f*b,.15f*b,k.legs,.75f);limb(waist+up*.04f,chest,.16f*b,.23f*b,k.top,.68f);
 {const float at[]={0,.5f,1},r[]={.17f*b,.22f*b,.26f*b};if(!machine)loft(waist,hip-V{0,.2f,0},at,r,3,.75f,k.top);
  const float a2[]={0,1},r2[]={.19f*b,.19f*b};loft(waist-up*.02f,waist+up*.06f,a2,r2,2,.75f,k.trim);}
 for(int i=0;i<2;i++){float s=i?1.f:-1.f;
  V sh=chest+up*.07f+V{s*.27f*b*std::cos(p.twist),0,s*.27f*b*std::sin(p.twist)};
  V el=sh+dirOf(p.arm[i],p.spread[i],s)*.31f;hand[i]=el+dirOf(p.arm[i]+p.elb[i],p.spread[i]*.4f,s)*.29f;
  limb(sh,el,.085f*b,.065f*b,k.top);limb(el,hand[i],.068f*b,.05f*b,machine?k.top:k.skin);
  float fist=k.kind==3?.17f:.075f;ball(hand[i],fist,fist,fist,k.boot);
  V h=hip+V{s*.11f*b,0,0},kn=h+dirOf(p.leg[i],0,s)*.44f,ft=kn+dirOf(p.leg[i]-p.knee[i],0,s)*.42f;
  limb(h,kn,.11f*b,.08f*b,k.legs);limb(kn,ft,.09f*b,.062f*b,k.boot);limb(ft,ft+V{0,-.02f,-.14f},.075f,.055f,k.boot);
  if(thrust>0){bool was=ink;ink=false;limb(ft,ft+dirOf(p.leg[i]-p.knee[i],0,s)*(thrust+std::sin(clk*40+i)*.07f),.085f,.008f,0x80f0ff);ink=was;}}
 limb(chest+up*.12f,neck,.07f,.065f,k.skin);ball(head,.17f,.19f,.17f,k.skin);
 bool wasInk=ink;ink=false;
 if(machine)limb(head+V{-.09f,.01f,-.16f},head+V{.09f,.01f,-.16f},.035f,.035f,0xff4030);
 else for(float s:{-1.f,1.f}){V e=head+V{s*.065f,-.005f,-.163f};ball(e,.03f,.046f,.018f,0x2a2440);ball(e+V{.008f,.018f,-.018f},.01f,.01f,.006f,0xffffff);
  limb(e+V{-.035f,.065f,0},e+V{.035f,.072f,0},.009f,.009f,k.hair);}
 ink=wasInk;
 if(k.kind==5)limb(head+V{-.15f,-.07f,-.13f},head+V{.15f,-.07f,-.13f},.075f,.075f,0x1c1c22);
 if(!machine){ball(head+V{0,.07f,.04f},.19f,.15f,.19f,k.hair);
  for(float x:{-.09f,.01f,.1f})limb(head+V{x,.15f,-.09f},head+V{x*1.5f+.02f,.07f,-.18f},.05f,.008f,k.hair);}
 V back=chest+V{0,.04f,.17f*b};
 if(k.kind==0){ball(head+V{0,.03f,.08f},.215f,.215f,.19f,0x236b65);ball(chest+V{-.31f,.13f,0},.16f,.11f,.16f,0xeadfc4);
  for(float s:{-.12f,.12f})cloth(waist+V{s,0,.15f},.66f,sway,.1f,0x236b65);}
 if(k.kind==1){for(float s:{-1.f,1.f}){float o=.5f+sway*.6f;
   limb(back+V{s*.1f,0,0},back+V{s*(.55f+o*.5f),.05f+o*.3f,.22f},.11f,.012f,0xeef2ea,.25f);
   limb(back+V{s*.1f,-.1f,0},back+V{s*(.4f+o*.4f),-.25f+o*.1f,.24f},.09f,.01f,0x5fae9c,.25f);}
  limb(head+V{-.13f,0,-.17f},head+V{.13f,0,-.17f},.04f,.04f,0xffb030,.6f);
  cloth(neck+V{.05f,0,.13f},.75f,std::max(sway,.15f),.07f,0xe0603a);}
 if(k.kind==2){limb(head+V{0,.08f,.17f},head+V{0,-.28f,.34f+sway*.3f},.09f,.012f,k.hair);
  ball(chest+V{.32f,.13f,0},.17f,.12f,.17f,0xc08a40);cloth(waist+V{.1f,0,.17f},.7f,sway,.09f,0xd8502a);}
 if(k.kind==3){for(float s:{-1.f,1.f})ball(chest+V{s*.36f,.15f,0},.24f,.16f,.22f,0x8d939c);
  ball(head+V{0,-.12f,-.08f},.13f,.12f,.11f,k.hair);}
}
static const Look heroLook[]={{0xf0c8a0,0x5a3a28,0x2f8f86,0x2b3f5c,0x6a4a34,0xd9a24a,1,0},
  {0xd8a878,0x20242c,0xeef2ea,0x5fae9c,0x34606a,0xffb030,.95f,1},
  {0xb87850,0xf4f0e8,0xe8962e,0x4a3434,0x6a3a28,0x3a2c34,1.05f,2},
  {0xc89070,0x4a3a30,0xb59a78,0x5a6b3a,0x6f757e,0xc8a060,1.4f,3}};
static Look lookFor(int h){Look k=heroLook[h];
 static const Uint32 alt[4][2][2]={{{0x6a3d7a,0xeadfc4},{0x2a2f45,0x60e0ff}},{{0x3b4a6b,0xffb030},{0xf0d8a0,0x5fae9c}},{{0x2e2a3a,0xe8962e},{0xd8d0c0,0xc85a20}},{{0x6b7a6a,0xc8a060},{0x4a4a58,0xd9a24a}}};
 if(outfit[h]>0){k.top=alt[h][outfit[h]-1][0];k.trim=alt[h][outfit[h]-1][1];}return k;}
static void drawPlayer(V pp){
 static float airAt=-9;bool air=!P.ground;if(air)airAt=clk;
 float speed=len({P.v.x,0,P.v.z}),dur=hero==2?.45f:.25f;
 Pose base=walkPose(P.walk,speed,air,0),p=base;rig={pp,P.yaw,0,hero==3?1.12f:1.f};
 if(!air&&clk-airAt<.18f)p.crouch=.4f*(1-(clk-airAt)/.18f); // landing squash
 bool flying=hero==1&&air&&(I.held||jetK>0);
 if(flying){for(int i=0;i<2;i++){p.leg[i]=-.1f-.15f*i;p.knee[i]=.25f+.35f*i;p.arm[i]=-.15f-.45f*jetK;p.spread[i]=.55f-.3f*jetK;p.elb[i]=.2f;}p.lean=.1f+jetK*1.1f;}
 if(hero==1&&I.fire){p.arm[1]=1.55f+p.lean;p.elb[1]=0;p.spread[1]=0;}
 if(P.atk>0&&hero!=1){float q=std::clamp(1-P.atk/dur,0.f,1.f),e=1-(1-q)*(1-q)*(1-q); // fast out, slow settle
  if(P.combo==2){for(int i=0;i<2;i++){p.arm[i]=3.f-2.3f*e;p.elb[i]=.3f;p.spread[i]=.05f;}p.lean=.5f*e;p.crouch=.3f*e;}
  else{int i=P.combo==0?1:0;p.arm[i]=-.6f+2.3f*e;p.elb[i]=1.6f*(1-e)+.1f;p.spread[i]=.7f*(1-e)+.1f;
   p.twist=(i?1:-1)*(.8f-1.6f*e);p.leg[1-i]=.55f;p.knee[1-i]=.4f;p.crouch=.12f;p.lean=.2f;}}
 if(P.parry>0){for(int i=0;i<2;i++){p.arm[i]=1.3f;p.elb[i]=1.6f;p.spread[i]=-.15f;}p.crouch=.15f;}
 bool carry=false;for(auto&q:props)carry|=q.st==1;
 if(hero==3&&charge>0){p.crouch=std::min(charge,1.f)*.6f;p.arm[0]=p.arm[1]=-.5f;}
 if(carry)for(int i=0;i<2;i++){p.arm[i]=3.f;p.elb[i]=.15f;}
 if(P.dodge>0){rig.roll=(1-P.dodge/T.dodgeTime)*6.283f;p.crouch=.65f;for(int i=0;i<2;i++){p.arm[i]=.9f;p.elb[i]=1.8f;}}
 if(P.inv>.3f&&P.dodge<=0)p.lean=-.3f;
 if(P.hp<=0){rig.roll=-1.5708f;rig.o.y-=.65f;}
 static Pose dp;blend(dp,base,p,18);

 thrust=flying&&fuel>0?.3f+.55f*jetK:0;
 V hand[2];person(p,lookFor(hero),std::min(speed/14+(air?.2f:0),.8f),hand);
 if(hero==0&&D.state==0){V c=hand[0]+V{-.08f,.08f,0};const float at[]={0,.1f,.9f,1},r[]={0,.21f,.21f,0};
  loft(c-V{.05f,0,0},c+V{.05f,0,0},at,r,4,1,0xd9a24a);ball(c-V{.05f,0,0},.04f,.09f,.09f,0xeadfc4);}
 if(hero==2&&D.state==0){V d=dirOf(p.arm[1]+p.elb[1]+1.1f,.15f,1),g=hand[1]+d*.14f;
  limb(hand[1]-d*.12f,g,.035f,.035f,0x3a2c34);limb(g+V{-.16f,0,0},g+V{.16f,0,0},.04f,.04f,0xc08a40);
  limb(g,g+d*1.45f,.11f,.015f,heat>=50?0xffd040:0xc85a20,.3f);}
 rig.roll=0;thrust=0;
}
static void drawFoe(const Foe&e,Uint32 c){
 Pose base=walkPose(e.walk,e.st==0?5.f:0.f,false,e.p.x),p=base;
 float wind=e.st==1?std::clamp(1-e.t/(e.kind==4?1.2f:e.kind==1?.9f:.65f),0.f,1.f):0;
 if(wind>0){p.arm[1]=3.f*wind;p.elb[1]=.7f;p.twist=.6f*wind;p.lean=-.2f*wind;p.crouch=.15f*wind;}
 if(e.st==2&&e.t>.45f){p.arm[1]=1.2f;p.elb[1]=.1f;p.twist=-.7f;p.lean=.4f;p.leg[0]=.6f;p.knee[0]=.5f;}
 if(e.st==3){p.lean=.3f+std::sin(clk*5)*.2f;p.crouch=.3f;p.arm[0]=p.arm[1]=.1f;}
 if(e.kind==1){p.arm[0]=1.2f;p.elb[0]=.7f;}
 if(e.flash>0)p.lean=-.35f;
 static Pose ed[64];blend(ed[(&e-&foes[0])&63],base,p,16);
 rig={e.p,e.yaw,0,bs};
 Look L{0x8a8f9a,0,c,0x3a3d46,0x2c2f36,0xd0b060,e.kind==4?1.35f:1.1f,4};
 if(e.kind==5){int a=adaptKind();L=Look{0xb88c6a,0x181818,a==0?0xc0392bu:a==1?0x2b6bd0u:a==2?0xd9a21bu:a==3?0x8a4bd0u:0x555a66u,0x2b2f3a,0x1c1c22,0xff4030,1.2f,5};}
 V hand[2];person(p,L,0,hand);
}
