#pragma once
// ---------- software renderer (z-buffer) ----------
const int W=960,H=540;
static Uint32 fb[W*H];static float zb[W*H];
static V eye,cr,cu,cf;static float focal;
#include "gpu.h"
static void raster(V a,V b,V c,Uint32 col){ // camera space, all z>near
 auto pr=[](V p){return V{W/2+p.x*focal/p.z,H/2-p.y*focal/p.z,1/p.z};};
 V p=pr(a),q=pr(b),s=pr(c);
 float area=(q.x-p.x)*(s.y-p.y)-(q.y-p.y)*(s.x-p.x);if(std::fabs(area)<1e-4f)return;
 int x0=(int)std::max(0.f,std::min({p.x,q.x,s.x})),x1=(int)std::min(W-1.f,std::max({p.x,q.x,s.x}));
 int y0=(int)std::max(0.f,std::min({p.y,q.y,s.y})),y1=(int)std::min(H-1.f,std::max({p.y,q.y,s.y}));
 for(int y=y0;y<=y1;y++)for(int x=x0;x<=x1;x++){
  float px=x+.5f,py=y+.5f;
  float u=((q.x-px)*(s.y-py)-(q.y-py)*(s.x-px))/area,v=((s.x-px)*(p.y-py)-(s.y-py)*(p.x-px))/area,w=1-u-v;
  if(u<0||v<0||w<0)continue;
  float iz=u*p.z+v*q.z+w*s.z;int i=y*W+x;if(iz>zb[i]){zb[i]=iz;fb[i]=col;}
 }
}
static void quad(V a,V b,V c,V d,Uint32 col){
 V in[4]={a,b,c,d},out[8];int n=0;const float nr=.1f;
 for(auto&p:in){V t=p-eye;p={dot(t,cr),dot(t,cu),dot(t,cf)};}
 if(useGpu){for(int i:{0,1,2,0,2,3}){V p=in[i];gv(p.x*focal/(W/2),p.y*focal/(H/2),(p.z-nr)*200/(200-nr),p.z,col);}return;} // GPU clips
 for(int i=0;i<4;i++){V p=in[i],q=in[(i+1)%4];
  if(p.z>nr)out[n++]=p;
  if((p.z>nr)!=(q.z>nr))out[n++]=p+(q-p)*((nr-p.z)/(q.z-p.z));}
 for(int i=1;i+1<n;i++)raster(out[0],out[i],out[i+1],col);
}
static Uint32 shade(Uint32 c,float s){return 0xff000000u|((Uint32)(((c>>16)&255)*s)<<16)|((Uint32)(((c>>8)&255)*s)<<8)|(Uint32)((c&255)*s);}
static bool ink=false;
static Uint32 cel(Uint32 c,V n){ // two hard light bands, cool shadows
 if(n.y>.7f)return shade(c,1);
 if(dot(n,{.45f,.3f,.84f})>.15f||dot(n,{-.8f,.2f,-.55f})>.6f)return shade(c,.86f);
 return 0xff000000u|((Uint32)(((c>>16)&255)*.72f)<<16)|((Uint32)(((c>>8)&255)*.76f)<<8)|(Uint32)((c&255)*.88f);}
static void box(V lo,V hi,Uint32 col,V o={},float yaw=0){
 V p[8],ctr{};float c=std::cos(yaw),s=std::sin(yaw);
 for(int i=0;i<8;i++){V v{i&1?hi.x:lo.x,i&2?hi.y:lo.y,i&4?hi.z:lo.z};p[i]=o+V{v.x*c-v.z*s,v.y,v.x*s+v.z*c}*bs;ctr=ctr+p[i]*.125f;}
 const int f[6][4]={{2,3,7,6},{0,1,3,2},{4,5,7,6},{0,2,6,4},{1,3,7,5},{0,1,5,4}};
 for(auto&k:f){V fc=(p[k[0]]+p[k[1]]+p[k[2]]+p[k[3]])*.25f;
  quad(p[k[0]],p[k[1]],p[k[2]],p[k[3]],cel(col,norm(fc-ctr)));}
 if(!ink)return; // outline: back faces of a slightly larger box
 V e[8];for(int i=0;i<8;i++)e[i]=p[i]+norm(p[i]-ctr)*.05f;
 for(auto&k:f){V fc=(p[k[0]]+p[k[1]]+p[k[2]]+p[k[3]])*.25f;
  if(dot(fc-ctr,fc-eye)>0)quad(e[k[0]],e[k[1]],e[k[2]],e[k[3]],0xff2a1f26);}
}
