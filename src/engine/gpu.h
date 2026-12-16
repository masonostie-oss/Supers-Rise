#pragma once
// SDL_GPU (Vulkan) backend. Included by render.h; vertices arrive already in clip space.
#include "shaders.h"
struct GV{float x,y,z,w,r,g,b,a;};
static std::vector<GV>gverts;static bool useGpu=false;
static SDL_GPUDevice*gdev;static SDL_GPUGraphicsPipeline*gpipe;static SDL_GPUBuffer*gvb;static SDL_GPUTransferBuffer*gtb;
static SDL_GPUTexture*gmsaa,*gdepth;static Uint32 gw,gh;static SDL_GPUSampleCount gms;static SDL_GPUTextureFormat gfmt;
static const Uint32 GCAP=600000;
static void gv(float x,float y,float z,float w,Uint32 c){gverts.push_back({x,y,z,w,((c>>16)&255)/255.f,((c>>8)&255)/255.f,(c&255)/255.f,1});}
static void gquad(float x0,float y0,float x1,float y1,float z,Uint32 c){
 gv(x0,y0,z,1,c);gv(x1,y0,z,1,c);gv(x1,y1,z,1,c);gv(x0,y0,z,1,c);gv(x1,y1,z,1,c);gv(x0,y1,z,1,c);}
static bool gpuInit(SDL_GPUTextureFormat fmt){
 gfmt=fmt;
 auto shader=[](const uint32_t*code,size_t n,SDL_GPUShaderStage st){
  SDL_GPUShaderCreateInfo i{};i.code=(const Uint8*)code;i.code_size=n;i.entrypoint="main";i.format=SDL_GPU_SHADERFORMAT_SPIRV;i.stage=st;
  return SDL_CreateGPUShader(gdev,&i);};
 gms=SDL_GPUTextureSupportsSampleCount(gdev,fmt,SDL_GPU_SAMPLECOUNT_4)?SDL_GPU_SAMPLECOUNT_4:SDL_GPU_SAMPLECOUNT_1;
 SDL_GPUVertexBufferDescription vb{0,sizeof(GV),SDL_GPU_VERTEXINPUTRATE_VERTEX,0};
 SDL_GPUVertexAttribute at[2]={{0,0,SDL_GPU_VERTEXELEMENTFORMAT_FLOAT4,0},{1,0,SDL_GPU_VERTEXELEMENTFORMAT_FLOAT4,16}};
 SDL_GPUColorTargetDescription ct{};ct.format=fmt;
 SDL_GPUGraphicsPipelineCreateInfo p{};
 p.vertex_shader=shader(kVert,sizeof kVert,SDL_GPU_SHADERSTAGE_VERTEX);p.fragment_shader=shader(kFrag,sizeof kFrag,SDL_GPU_SHADERSTAGE_FRAGMENT);
 if(!p.vertex_shader||!p.fragment_shader)return false;
 p.vertex_input_state={&vb,1,at,2};p.primitive_type=SDL_GPU_PRIMITIVETYPE_TRIANGLELIST;p.multisample_state.sample_count=gms;
 p.depth_stencil_state.compare_op=SDL_GPU_COMPAREOP_LESS_OR_EQUAL;p.depth_stencil_state.enable_depth_test=true;p.depth_stencil_state.enable_depth_write=true;
 p.target_info.color_target_descriptions=&ct;p.target_info.num_color_targets=1;
 p.target_info.depth_stencil_format=SDL_GPU_TEXTUREFORMAT_D32_FLOAT;p.target_info.has_depth_stencil_target=true;
 gpipe=SDL_CreateGPUGraphicsPipeline(gdev,&p);
 SDL_GPUBufferCreateInfo bi{SDL_GPU_BUFFERUSAGE_VERTEX,GCAP*sizeof(GV),0};gvb=SDL_CreateGPUBuffer(gdev,&bi);
 SDL_GPUTransferBufferCreateInfo ti{SDL_GPU_TRANSFERBUFFERUSAGE_UPLOAD,GCAP*sizeof(GV),0};gtb=SDL_CreateGPUTransferBuffer(gdev,&ti);
 return gpipe&&gvb&&gtb;
}
static SDL_GPUTexture*target(SDL_GPUTextureFormat f,SDL_GPUTextureUsageFlags u){
 SDL_GPUTextureCreateInfo i{};i.type=SDL_GPU_TEXTURETYPE_2D;i.format=f;i.usage=u;i.width=gw;i.height=gh;
 i.layer_count_or_depth=1;i.num_levels=1;i.sample_count=gms;return SDL_CreateGPUTexture(gdev,&i);}
static void gpuDraw(SDL_GPUCommandBuffer*cmd,SDL_GPUTexture*out,Uint32 w,Uint32 h){
 Uint32 n=std::min((Uint32)gverts.size(),GCAP/3*3);if(!n)return;
 SDL_memcpy(SDL_MapGPUTransferBuffer(gdev,gtb,true),gverts.data(),n*sizeof(GV));SDL_UnmapGPUTransferBuffer(gdev,gtb);
 SDL_GPUCopyPass*cp=SDL_BeginGPUCopyPass(cmd);SDL_GPUTransferBufferLocation src{gtb,0};SDL_GPUBufferRegion dst{gvb,0,n*(Uint32)sizeof(GV)};
 SDL_UploadToGPUBuffer(cp,&src,&dst,true);SDL_EndGPUCopyPass(cp);
 if(w!=gw||h!=gh){if(gdepth)SDL_ReleaseGPUTexture(gdev,gdepth);if(gmsaa)SDL_ReleaseGPUTexture(gdev,gmsaa);
  gw=w;gh=h;gdepth=target(SDL_GPU_TEXTUREFORMAT_D32_FLOAT,SDL_GPU_TEXTUREUSAGE_DEPTH_STENCIL_TARGET);
  gmsaa=gms!=SDL_GPU_SAMPLECOUNT_1?target(gfmt,SDL_GPU_TEXTUREUSAGE_COLOR_TARGET):nullptr;}
 SDL_GPUColorTargetInfo c{};c.texture=gmsaa?gmsaa:out;c.load_op=SDL_GPU_LOADOP_CLEAR;c.clear_color={0,0,0,1};
 c.store_op=gmsaa?SDL_GPU_STOREOP_RESOLVE:SDL_GPU_STOREOP_STORE;c.resolve_texture=gmsaa?out:nullptr;
 SDL_GPUDepthStencilTargetInfo d{};d.texture=gdepth;d.clear_depth=1;d.load_op=SDL_GPU_LOADOP_CLEAR;d.store_op=SDL_GPU_STOREOP_DONT_CARE;
 SDL_GPURenderPass*rp=SDL_BeginGPURenderPass(cmd,&c,1,&d);
 float k=std::min(w/960.f,h/540.f);SDL_GPUViewport vp{(w-960*k)/2,(h-540*k)/2,960*k,540*k,0,1}; // 16:9 letterbox
 SDL_SetGPUViewport(rp,&vp);SDL_BindGPUGraphicsPipeline(rp,gpipe);SDL_GPUBufferBinding bb{gvb,0};SDL_BindGPUVertexBuffers(rp,0,&bb,1);
 SDL_DrawGPUPrimitives(rp,n,1,0,0);SDL_EndGPURenderPass(rp);
}
