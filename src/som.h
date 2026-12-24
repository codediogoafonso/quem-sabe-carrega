// Efeitos e música feitos por síntese, sem ficheiros de som.
#pragma once
#include "base.h"
#include <atomic>
#include <mutex>
enum Som{S_BUZZ1,S_BUZZ2,S_CERTO,S_ERRADO,S_TIQUE,S_NAV,S_OK,S_PALMAS,S_RIRE,S_BUM,S_FALA,S_RUFAR,S_VITORIA,S_ROUBO,S_REVELA};
struct Mesa{
  struct Voz{int s;float t,p;uint32_t r;float lp;};
  std::mutex mx;std::vector<Voz> v;double mt=0;float mvol=0,mAlvo=0;int modo=0;uint32_t rr=1;
  void toca(int s,float p=1){std::lock_guard<std::mutex> g(mx);if(v.size()<40)v.push_back({s,0,p,rr+=7919,0});}
  void musica(int m){std::lock_guard<std::mutex> g(mx);if(m!=modo){modo=m;mt=0;}mAlvo=m?1.f:0.f;}
  // ---------- voz gravada (ADPCM IMA de 4 bits, 22 050 Hz)
  std::vector<uint8_t> banco;std::map<uint32_t,std::pair<uint32_t,uint32_t>> indice;std::vector<int16_t> vz;double vp=0;float vAtraso=0,vNivel=0,abafa=1;bool vAtiva=false;
  bool carregaVoz(std::vector<uint8_t>&&b){auto u=[&](size_t i){uint32_t v;memcpy(&v,&b[i],4);return v;};if(b.size()<8||u(0)!=0x31565351)return false;uint32_t n=u(4);size_t ini=8+(size_t)n*12;if(ini>b.size())return false;for(uint32_t i=0;i<n;i++){uint32_t h=u(8+i*12),p=u(12+i*12),q=u(16+i*12);if(ini+p+(q+1)/2<=b.size())indice[h]={(uint32_t)(ini+p),q};}banco=std::move(b);return true;}
  static constexpr float TOM=.95f;// um pouco mais grave
  float fala(uint32_t h,float atraso=0){// devolve a duração em segundos, 0 se não houver gravação
    auto i=indice.find(h);if(i==indice.end()){cala();return 0;}static const int P[89]={7,8,9,10,11,12,13,14,16,17,19,21,23,25,28,31,34,37,41,45,50,55,60,66,73,80,88,97,107,118,130,143,157,173,190,209,230,253,279,307,337,371,408,449,494,544,598,658,724,796,876,963,1060,1166,1282,1411,1552,1707,1878,2066,2272,2499,2749,3024,3327,3660,4026,4428,4871,5358,5894,6484,7132,7845,8630,9493,10442,11487,12635,13899,15289,16818,18500,20350,22385,24623,27086,29794,32767};static const int I[8]={-1,-1,-1,-1,2,4,6,8};
    uint32_t n=i->second.second;const uint8_t*b=&banco[i->second.first];std::vector<int16_t> s(n);int pr=0,k=0;for(uint32_t j=0;j<n;j++){int c=(b[j>>1]>>(4*(j&1)))&15,p=P[k],r=p>>3;if(c&4)r+=p;if(c&2)r+=p>>1;if(c&1)r+=p>>2;pr=std::max(-32768,std::min(32767,c&8?pr-r:pr+r));k=std::max(0,std::min(88,k+I[c&7]));s[j]=(int16_t)pr;}
    std::lock_guard<std::mutex> g(mx);vz.swap(s);vp=0;vAtraso=atraso;vAtiva=true;return n/22050.f/TOM+atraso;}
  void cala(){std::lock_guard<std::mutex> g(mx);vAtiva=false;vNivel=0;}
  bool aFalar(){std::lock_guard<std::mutex> g(mx);return vAtiva&&vAtraso<=0;}
  float nivel(){std::lock_guard<std::mutex> g(mx);return vNivel;}
  float voz(float dt){if(!vAtiva)return 0;if(vAtraso>0){vAtraso-=dt;return 0;}size_t i=(size_t)vp;if(i+1>=vz.size()){vAtiva=false;vNivel=0;return 0;}float f=(float)(vp-i),a=mix(vz[i],vz[i+1],f)/32768.f;vp+=22050.0/48000*TOM;vNivel+=(std::fabs(a)-vNivel)*.0025f;return a;}
  static float seno(float f,float t){return std::sin(6.2831853f*f*t);}
  static float quad(float f,float t){float x=std::fmod(f*t,1.f);return x<.5f?1.f:-1.f;}
  static float tri(float f,float t){float x=std::fmod(f*t,1.f);return 4*std::fabs(x-.5f)-1;}
  static float ruido(uint32_t&r){r=r*1664525u+1013904223u;return (float)(r>>8)/8388608.f-1;}
  static float env(float t,float a,float d){return t<a?t/a:std::exp(-(t-a)/d);}
  static float nota(int n){return 440*std::pow(2.f,(n-69)/12.f);}
  static float um(Voz&q,bool&fim){float t=q.t,o=0;auto seq=[&](const int*n,int c,float passo,float d){for(int i=0;i<c;i++){float u=t-i*passo;if(u>0){float f=nota(n[i])*q.p;o+=(tri(f,u)*.6f+seno(f*2,u)*.25f)*env(u,.004f,d);}}};
    switch(q.s){
    case S_BUZZ1:case S_BUZZ2:{float f=q.s==S_BUZZ1?196.f:294.f;o=(quad(f,t)*.35f+quad(f*1.005f,t)*.35f+seno(f*.5f,t)*.4f)*(t<.38f?1:std::exp(-(t-.38f)/.05f));fim=t>.7f;break;}
    case S_CERTO:{const int n[]={76,79,84,88};seq(n,4,.075f,.28f);o*=.55f;fim=t>1.4f;break;}
    case S_ERRADO:{float f=mix(185,120,lim(t/.6f));o=(quad(f,t)*.3f+quad(f*1.06f,t)*.3f)*(t<.5f?1:std::exp(-(t-.5f)/.06f));fim=t>.9f;break;}
    case S_TIQUE:o=seno(1500*q.p,t)*env(t,.001f,.018f)*.5f;fim=t>.12f;break;
    case S_NAV:o=tri(660*q.p,t)*env(t,.002f,.03f)*.35f;fim=t>.2f;break;
    case S_OK:{const int n[]={72,79};seq(n,2,.06f,.12f);o*=.45f;fim=t>.6f;break;}
    case S_PALMAS:{float n=ruido(q.r);q.lp+=(n-q.lp)*.55f;float e=lim(t/.25f)*lim((2.6f-t)/1.4f);float g=.55f+.45f*std::fabs(ruido(q.r));o=(n-q.lp)*e*g*.33f;fim=t>2.6f;break;}
    case S_RIRE:{for(int i=0;i<7;i++){float u=t-i*.13f;if(u>0)for(int k=0;k<4;k++){float f=(170+k*63+i%2*20)*(1-.25f*u);o+=(seno(f,u)+.5f*seno(f*2,u)+.25f*seno(f*3,u))*env(u,.012f,.05f)*.09f;}}fim=t>1.4f;break;}
    case S_BUM:{float n=ruido(q.r);q.lp+=(n-q.lp)*mix(.4f,.03f,lim(t/.8f));o=q.lp*2.6f*std::exp(-t/.55f)+seno(mix(95,32,lim(t/.5f)),t)*std::exp(-t/.4f);fim=t>2.4f;break;}
    case S_FALA:{float f=150*q.p;o=(quad(f,t)*.25f+seno(f*2.6f,t)*.35f+seno(f*4.1f,t)*.12f)*env(t,.008f,.03f)*.32f;fim=t>.16f;break;}
    case S_RUFAR:{float n=ruido(q.r);q.lp+=(n-q.lp)*.35f;float a=std::fmod(t*22,1.f);o=q.lp*std::exp(-a*3.f)*lim(t/1.2f)*.8f;fim=t>1.6f;break;}
    case S_VITORIA:{const int n[]={67,72,76,79,76,79,84};seq(n,7,.14f,.5f);o*=.6f;fim=t>3;break;}
    case S_ROUBO:{const int n[]={84,80,77,72};seq(n,4,.07f,.15f);o*=.5f;fim=t>1;break;}
    case S_REVELA:{const int n[]={60,64,67,71};seq(n,4,.03f,.5f);o*=.35f;fim=t>1.5f;break;}
    default:fim=true;}
    return o;}
  float banda(){// modos: 1 genérico, 2 a pensar, 3 tensão
    double t=mt;float bpm=modo==1?124.f:modo==2?92.f:140.f,b=60/bpm/2;int p=(int)(t/b);float u=(float)(t-p*b),o=0;static const int ac[4][3]={{60,64,67},{57,60,64},{65,69,72},{67,71,74}};int c=(p/8)%4;
    if(modo==1){int bx=ac[c][0]-24;o+=tri(nota(p%4==3?bx+7:bx),u)*env(u,.004f,.14f)*.5f;if(p%2)for(int k=0;k<3;k++)o+=quad(nota(ac[c][k]),u)*env(u,.004f,.06f)*.05f;static const int m[16]={7,-1,4,7,9,-1,7,4,5,-1,4,2,4,-1,-1,-1};int n=m[p%16];if(n>=0)o+=tri(nota(72+n),u)*env(u,.004f,.16f)*.16f;if(p%2==0)o+=seno(mix(120,45,lim(u/.08f)),u)*env(u,.001f,.07f)*.5f;}
    if(modo==2){static const int m[16]={0,3,7,3,0,3,7,3,-2,2,5,2,-2,2,5,2};o+=seno(nota(60+m[p%16]),u)*env(u,.004f,.16f)*.2f;if(p%8==0)o+=tri(nota(36+(p/8%2?-2:0)),u)*env(u,.01f,.5f)*.4f;if(p%4==2)o+=seno(2200,u)*env(u,.001f,.012f)*.08f;}
    if(modo==3){static const int m[8]={0,0,1,0,0,0,3,1};o+=quad(nota(40+m[p%8]),u)*env(u,.003f,.07f)*.16f+tri(nota(28),u)*env(u,.003f,.1f)*.4f;if(p%4==0)o+=seno(mix(110,40,lim(u/.08f)),u)*env(u,.001f,.08f)*.6f;}
    return o;}
  void mistura(float*o,int n){std::lock_guard<std::mutex> g(mx);const float dt=1/48000.f;for(int i=0;i<n;i++){float s=0;for(auto&q:v){bool f=false;s+=um(q,f);q.t+=dt;if(f)q.s=-1;}mvol+=(mAlvo-mvol)*.00006f;{float v0=voz(dt);abafa+=((vAtiva&&vAtraso<=0?.32f:1.f)-abafa)*.0004f;s=s*(.45f+.55f*abafa)+v0*1.15f;if(modo)s+=banda()*mvol*.42f*abafa;}mt+=dt;s=std::tanh(s*.8f);o[i*2]=o[i*2+1]=s;if((i&63)==63)v.erase(std::remove_if(v.begin(),v.end(),[](const Voz&q){return q.s<0;}),v.end());}}
};
