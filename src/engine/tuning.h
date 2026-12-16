#pragma once
// ---------- tuning (tuning.ini, reloaded every second) ----------
struct Tune{float run=9,accel=70,airAccel=20,gravity=28,jump=10,coyote=.10f,buffer=.15f,
 dodgeSpeed=18,dodgeTime=.22f,dodgeCool=.35f,discSpeed=32,bounces=4,seek=14,hitstop=.05f,sens=.0025f,counterWin=.3f,iframes=.25f;} T;
struct K{const char*n;float*v;} keys[]={{"run",&T.run},{"accel",&T.accel},{"air_accel",&T.airAccel},{"gravity",&T.gravity},
 {"jump",&T.jump},{"coyote",&T.coyote},{"buffer",&T.buffer},{"dodge_speed",&T.dodgeSpeed},{"dodge_time",&T.dodgeTime},
 {"dodge_cooldown",&T.dodgeCool},{"disc_speed",&T.discSpeed},{"bounces",&T.bounces},{"seek_range",&T.seek},{"hitstop",&T.hitstop},{"mouse_sens",&T.sens},{"counter_window",&T.counterWin},{"iframes",&T.iframes}};
static void tuning(){
 FILE*f=fopen("tuning.ini","r");
 if(!f){ if((f=fopen("tuning.ini","w"))){for(auto&k:keys)fprintf(f,"%s=%g\n",k.n,*k.v);fclose(f);} return; }
 char line[128],n[64];float v;
 while(fgets(line,sizeof line,f)) if(sscanf(line," %63[^= ] = %f",n,&v)==2) for(auto&k:keys) if(!strcmp(n,k.n))*k.v=v;
 fclose(f);
}

