// Tipos comuns ao jogo e às plataformas.
#pragma once
#include <cmath>
#include <cstdint>
#include <cstring>
#include <string>
#include <vector>
#include <map>
#include <functional>
#include <algorithm>
struct V3{float x=0,y=0,z=0;};
inline V3 operator+(V3 a,V3 b){return{a.x+b.x,a.y+b.y,a.z+b.z};}
inline V3 operator-(V3 a,V3 b){return{a.x-b.x,a.y-b.y,a.z-b.z};}
inline V3 operator*(V3 a,float s){return{a.x*s,a.y*s,a.z*s};}
inline float dot(V3 a,V3 b){return a.x*b.x+a.y*b.y+a.z*b.z;}
inline V3 cruz(V3 a,V3 b){return{a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x};}
inline float comp(V3 a){return std::sqrt(dot(a,a));}
inline V3 norm(V3 a){float l=comp(a);return l>1e-6f?a*(1/l):V3{0,1,0};}
inline float mix(float a,float b,float t){return a+(b-a)*t;}
inline V3 mix(V3 a,V3 b,float t){return a+(b-a)*t;}
inline float lim(float v,float a=0,float b=1){return v<a?a:v>b?b:v;}
inline float suave(float v){v=lim(v);return v*v*(3-2*v);}
struct Cor{float r=1,g=1,b=1,a=1;};
inline float lin(float c){return c<=.04045f?c/12.92f:std::pow((c+.055f)/1.055f,2.4f);}
inline Cor hex(uint32_t h,float a=1){return{((h>>16)&255)/255.f,((h>>8)&255)/255.f,(h&255)/255.f,a};}
inline Cor hexLin(uint32_t h){Cor c=hex(h);return{lin(c.r),lin(c.g),lin(c.b),1};}
// Matriz por linhas, vetores em coluna: p' = M*p
struct M4{float m[4][4]={{1,0,0,0},{0,1,0,0},{0,0,1,0},{0,0,0,1}};};
inline M4 operator*(const M4&a,const M4&b){M4 r;for(int i=0;i<4;i++)for(int j=0;j<4;j++){float s=0;for(int k=0;k<4;k++)s+=a.m[i][k]*b.m[k][j];r.m[i][j]=s;}return r;}
inline V3 ponto(const M4&a,V3 p){return{a.m[0][0]*p.x+a.m[0][1]*p.y+a.m[0][2]*p.z+a.m[0][3],a.m[1][0]*p.x+a.m[1][1]*p.y+a.m[1][2]*p.z+a.m[1][3],a.m[2][0]*p.x+a.m[2][1]*p.y+a.m[2][2]*p.z+a.m[2][3]};}
inline V3 direcao(const M4&a,V3 p){return{a.m[0][0]*p.x+a.m[0][1]*p.y+a.m[0][2]*p.z,a.m[1][0]*p.x+a.m[1][1]*p.y+a.m[1][2]*p.z,a.m[2][0]*p.x+a.m[2][1]*p.y+a.m[2][2]*p.z};}
inline M4 mover(V3 t){M4 r;r.m[0][3]=t.x;r.m[1][3]=t.y;r.m[2][3]=t.z;return r;}
inline M4 escala(float s){M4 r;r.m[0][0]=r.m[1][1]=r.m[2][2]=s;return r;}
inline M4 escala(V3 s){M4 r;r.m[0][0]=s.x;r.m[1][1]=s.y;r.m[2][2]=s.z;return r;}
inline M4 rodX(float a){M4 r;float c=std::cos(a),s=std::sin(a);r.m[1][1]=c;r.m[1][2]=-s;r.m[2][1]=s;r.m[2][2]=c;return r;}
inline M4 rodY(float a){M4 r;float c=std::cos(a),s=std::sin(a);r.m[0][0]=c;r.m[0][2]=s;r.m[2][0]=-s;r.m[2][2]=c;return r;}
inline M4 rodZ(float a){M4 r;float c=std::cos(a),s=std::sin(a);r.m[0][0]=c;r.m[0][1]=-s;r.m[1][0]=s;r.m[1][1]=c;return r;}
inline M4 base(V3 x,V3 y,V3 z,V3 t){M4 r;r.m[0][0]=x.x;r.m[1][0]=x.y;r.m[2][0]=x.z;r.m[0][1]=y.x;r.m[1][1]=y.y;r.m[2][1]=y.z;r.m[0][2]=z.x;r.m[1][2]=z.y;r.m[2][2]=z.z;r.m[0][3]=t.x;r.m[1][3]=t.y;r.m[2][3]=t.z;return r;}
inline M4 deAte(V3 a,V3 b){// rotação mínima que leva a para b (unitários)
  V3 v=cruz(a,b);float c=dot(a,b);M4 r;if(c<-.9999f)return rodY(3.14159265f);float k=1/(1+c);
  r.m[0][0]=v.x*v.x*k+c;r.m[0][1]=v.x*v.y*k-v.z;r.m[0][2]=v.x*v.z*k+v.y;r.m[1][0]=v.x*v.y*k+v.z;r.m[1][1]=v.y*v.y*k+c;r.m[1][2]=v.y*v.z*k-v.x;r.m[2][0]=v.x*v.z*k-v.y;r.m[2][1]=v.y*v.z*k+v.x;r.m[2][2]=v.z*v.z*k+c;return r;}
inline M4 olhar(V3 o,V3 alvo){V3 z=norm(o-alvo),x=norm(cruz({0,1,0},z)),y=cruz(z,x);M4 r;r.m[0][0]=x.x;r.m[0][1]=x.y;r.m[0][2]=x.z;r.m[0][3]=-dot(x,o);r.m[1][0]=y.x;r.m[1][1]=y.y;r.m[1][2]=y.z;r.m[1][3]=-dot(y,o);r.m[2][0]=z.x;r.m[2][1]=z.y;r.m[2][2]=z.z;r.m[2][3]=-dot(z,o);return r;}
inline M4 perspetiva(float graus,float asp,float n,float f){M4 r;float t=1/std::tan(graus*.00872664626f);r.m[0][0]=t/asp;r.m[1][1]=t;r.m[2][2]=f/(n-f);r.m[2][3]=n*f/(n-f);r.m[3][2]=-1;r.m[3][3]=0;return r;}
inline M4 orto(float w,float h,float n,float f){M4 r;r.m[0][0]=2/w;r.m[1][1]=2/h;r.m[2][2]=1/(n-f);r.m[2][3]=n/(n-f);return r;}

// Vértice de 28 bytes, igual ao do ficheiro de modelos
struct Vtx{float p[3];int8_t n[4];uint8_t c[4];uint16_t uv[2];uint8_t o[4];};
static_assert(sizeof(Vtx)==28,"vertice");
struct VtxUI{float p[4],uv[2],c[4],prm[4],modo;};
enum{F_SOMA=1,F_LUZES=2,F_LISO=4,F_BRILHO=8,F_DUPLA=16,F_PUBLICO=32};
struct Desenho{int malha=0,tex=-1,ossos=-1;int flags=0;M4 w;Cor cor;float rugoso=.7f,metal=0,emite=0,pelo=0;Cor corPelo;bool sombra=true;};
struct Ossos{float l[10][3][4];};
struct Quadro{M4 vp,luz;V3 olho;float t=0,px=1,py=1;std::vector<Desenho> d;std::vector<Ossos> ossos;std::vector<VtxUI> ui;void limpa(){d.clear();ossos.clear();ui.clear();}};
enum Botao{B_A=1,B_B=2,B_X=4,B_Y=8,B_CIMA=16,B_BAIXO=32,B_ESQ=64,B_DIR=128,B_BUZZ=256,B_START=512,B_BACK=1024};
struct Comando{bool ligado=false;uint32_t b=0;float vibra=0;};
constexpr int MAX_COMANDOS=8;
// O que cada plataforma tem de oferecer
struct Plataforma{
  virtual ~Plataforma(){}
  virtual std::vector<uint8_t> le(const std::string&nome)=0;          // ficheiro de dados do jogo
  virtual std::vector<uint8_t> leGuardado(const std::string&nome)=0;  // ficheiro gravado pelo jogador
  virtual void guarda(const std::string&nome,const std::vector<uint8_t>&d)=0;
  virtual int malha(const Vtx*v,int n,const void*i,int ni,bool i32)=0;
  virtual int textura(int w,int h,const uint8_t*d,bool r8)=0;
};
struct Jogo;
Jogo*criaJogo(Plataforma*);
void passoJogo(Jogo*,float dt,Comando*comandos,float aspeto,Quadro&q);
void somJogo(Jogo*,float*estereo,int quadros);// 48 kHz, chamado pela thread de som
void sementeJogo(Jogo*,uint32_t);bool acabou(Jogo*);void jogadoresJogo(Jogo*,std::string&,std::string&);std::string resumo(Jogo*);
void demoJogo(Jogo*,const char*cena);// salta para uma cena (testes)
