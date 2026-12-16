#pragma once
// ---------- Bunker hub: pick mission, hero and outfit. Progress is saved in save.txt ----------
static V npcPos[3]={{-10,0,2.5f},{10,0,2.5f},{0,0,-3}};
static std::string hubMsg;static float hubMsgT=0,padT=0;
static const char*npcLines[]={"BASTION: Disc's tuned. Don't let Archon predict you.","VECTOR: ...I'll tell you everything. After the next mission.",
 "SOLARI: That fire isn't Archon's to burn.","CRAG: Show me something big to hit."};
static int npcHero(int slot){int c=-1;for(int h=0;h<4;h++)if(h!=hero&&++c==slot)return h;return 0;}
static int unlocked(){return std::min(__builtin_popcount(cleared),2);}
static void saveGame(){std::ofstream f("save.txt");f<<"pz2 "<<cleared<<' '<<hero<<' '<<level;for(float t:bestT)f<<' '<<t;for(int o:outfit)f<<' '<<o;}
static void loadGame(){
 std::ifstream f("save.txt");std::string tag;
 if(f>>tag&&(tag=="pz1"||tag=="pz2")){f>>cleared>>hero>>level;for(int i=0;i<(tag=="pz1"?3:4);i++)f>>bestT[i];for(int&o:outfit)f>>o;}
 hero=std::clamp(hero,0,3);level=std::clamp(level,0,3);for(int&o:outfit)o=std::clamp(o,0,2);
}
static void hubSetup(){
 mhx=14;mhz=10;world=walls();
 auto b=[&](V a,V c,Uint32 k){world.push_back({a,c,k});};
 b({-2,0,-9.6f},{2,1.2f,-8.4f},0x30343c);b({-9.5f,0,-6.6f},{-6.5f,2.6f,-5.4f},0x4a5260);b({6.5f,0,-6.6f},{9.5f,1.8f,-5.4f},0x6a5a48);
 b({-13,0,-9},{-11.5f,4,-7.5f},0x7a7f8a);b({11.5f,0,-9},{13,4,-7.5f},0x7a7f8a);
 P.p={0,0,0};padT=0;
}
static void enterHub(){hubMode=true;mission=false;restart();saveGame();}
static void hubUse(){
 const V st[3]={{0,0,-8},{-8,0,-5},{8,0,-5}};int pick_=-1;float bd=3;
 for(int i=0;i<3;i++)if(len(st[i]-P.p)<bd){bd=len(st[i]-P.p);pick_=i;}
 for(int i=0;i<3;i++)if(len(npcPos[i]-P.p)<bd){bd=len(npcPos[i]-P.p);pick_=3+i;}
 if(pick_<0)return;sfx(700,.06f,0);
 if(pick_==0)level=(level+1)%4;
 else if(pick_==1){hero=(hero+1)%4;P.hp=100;heat=0;charge=0;props.clear();}
 else if(pick_==2){if(unlocked()==0){hubMsg="Clear a mission to unlock outfits.";hubMsgT=3;}else outfit[hero]=(outfit[hero]+1)%(unlocked()+1);}
 else{hubMsg=npcLines[npcHero(pick_-3)];hubMsgT=4;}
 saveGame();
}
static void hubUpdate(float dt){
 hubMsgT-=dt;
 if(len(P.p-V{0,0,7})<1.8f){padT+=dt;if(padT>1)launchReq=true;}else padT=0;
}
