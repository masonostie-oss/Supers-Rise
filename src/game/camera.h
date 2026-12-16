#pragma once
static V cr_shake(float a){return {std::sin(clk*90)*a*.4f,std::sin(clk*71)*a*.3f,0};}
static void render(V pp){
 V f=fwd(),focus=pp+V{0,1.7f,0};
 eye=focus-f*4.6f+V{std::cos(C.yaw)*.8f,0,std::sin(C.yaw)*.8f};
 eye=eye+cr_shake(shake);
 eye.x=std::clamp(eye.x,.2f-mhx,mhx-.2f);eye.z=std::clamp(eye.z,.2f-mhz,mhz-.2f);eye.y=std::max(eye.y,.3f);
 for(int i=1;i<=16;i++){V q=focus+(eye-focus)*(i/16.f);bool hit=false;for(auto&b:world)hit|=overlap(q,.25f,.1f,b);
  if(hit){float k=(i-1)/16.f;eye=focus+(eye-focus)*k;eye.y+=(1-k)*2.5f;
   f=norm(norm(focus+norm({f.x,0,f.z})*.4f-V{0,.2f,0}-eye)*(1-k*k)+f*(k*k));break;}} // keep hero in frame // pull in, lift and look down // camera never clips into blocks
 cf=f;cr={std::cos(C.yaw),0,std::sin(C.yaw)};
 cu={cr.y*cf.z-cr.z*cf.y,cr.z*cf.x-cr.x*cf.z,cr.x*cf.y-cr.y*cf.x};
 focal=(W/2)/std::tan(C.fov*.5f*3.14159f/180);
 if(useGpu){gverts.clear();for(int i:{0,1,2,0,2,3}){bool top=i>1;gv(i==1||i==2?1.f:-1.f,top?1.f:-1.f,.99999f,1,top?0x3d78c0:0xd8e4d0);}}
 else{for(int y=0;y<H;y++){int t=y*255/H;std::fill(fb+y*W,fb+(y+1)*W,0xff000000u|((61+t*155/255)<<16)|((120+t*108/255)<<8)|(192+t*16/255));}std::fill(zb,zb+W*H,0.f);}
 for(int x=(int)std::max(-mhx,std::floor((eye.x-48)/2)*2);x<std::min(mhx,eye.x+48);x+=2)for(int z=(int)std::max(-mhz,std::floor((eye.z-48)/2)*2);z<std::min(mhz,eye.z+48);z+=2){float a=(float)x,b=(float)z;
  quad({a,0,b},{a+2,0,b},{a+2,0,b+2},{a,0,b+2},shade(((x+z)/2)&1?0x7f9a5e:0x88a466,1));}
 scenery();
 for(auto&b:world)box(b.lo,b.hi,0xff000000u|((((b.col&0xfefefe)>>1)+0x6c6250)&0xffffff));
 actors(pp);ink=false;
 if(D.state&&hero==0)box({-.35f,-.05f,-.35f},{.35f,.05f,.35f},0xffd84a,D.p,D.t*25);

}

