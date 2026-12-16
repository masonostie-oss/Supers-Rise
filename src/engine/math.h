#pragma once
struct V { float x=0,y=0,z=0; };
static V operator+(V a,V b){return {a.x+b.x,a.y+b.y,a.z+b.z};}
static V operator-(V a,V b){return {a.x-b.x,a.y-b.y,a.z-b.z};}
static V operator*(V a,float s){return {a.x*s,a.y*s,a.z*s};}
static float dot(V a,V b){return a.x*b.x+a.y*b.y+a.z*b.z;}
static float len(V a){return std::sqrt(dot(a,a));}
static V norm(V a){float l=len(a);return l>1e-5f?a*(1/l):V{};}

