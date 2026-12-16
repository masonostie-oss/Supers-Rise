#version 450
layout(location=0) in vec4 p;layout(location=1) in vec4 c;layout(location=0) out vec4 v;
void main(){gl_Position=p;float f=p.w>1.0?smoothstep(35.0,110.0,p.w):0.0;v=vec4(mix(c.rgb,vec3(0.77,0.86,0.85),f),1.0);}
