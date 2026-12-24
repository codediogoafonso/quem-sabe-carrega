// Personagens: modelos, poses (com cinemática inversa), caras e personalização.
#pragma once
#include "base.h"
struct Parte{int malha,slot,fl,tex;float rug,metal,emi,op;};
struct Modelos{std::map<std::string,std::vector<Parte>> g;std::vector<std::array<float,5>> brilhos;
  bool carrega(Plataforma*p){auto d=p->le("modelos.bin");if(d.size()<16)return false;const uint8_t*b=d.data(),*fim=b+d.size();auto u=[&]{uint32_t v;memcpy(&v,b,4);b+=4;return v;};auto f=[&]{float v;memcpy(&v,b,4);b+=4;return v;};if(u()!=0x31435351)return false;uint32_t n=u(),nt=u(),nb=u();std::vector<std::pair<std::string,Parte>> tmp;
    for(uint32_t i=0;i<n;i++){char nm[33]={};memcpy(nm,b,32);b+=32;Parte q;q.slot=u();q.fl=u();q.tex=(int)u()-1;uint32_t nv=u(),ni=u();q.rug=f();q.metal=f();q.emi=f();q.op=f();const Vtx*v=(const Vtx*)b;b+=nv*28;bool g32=nv>=65536;const void*ix=b;b+=g32?ni*4:((ni+1)/2)*4;if(b>fim)return false;q.malha=p->malha(v,nv,ix,ni,g32);tmp.push_back({nm,q});}
    std::vector<int> t;for(uint32_t i=0;i<nt;i++){int w=u(),h=u();t.push_back(p->textura(w,h,b,false));b+=(size_t)w*h*4;}for(uint32_t i=0;i<nb;i++){std::array<float,5> a;for(auto&x:a)x=f();brilhos.push_back(a);}
    for(auto&q:tmp){if(q.second.tex>=0)q.second.tex=t[q.second.tex];g[q.first].push_back(q.second);}return true;}
};
struct Op{const char*nome;const char*id;};
static const std::vector<Op> CABM={{"Curto","curto"},{"Ondas","ondas"},{"Popa","popa"},{"Caracóis","caracois"},{"Rapado","rapado"},{"Apanhado","samurai"},{"Careca","careca"}},CABF={{"Comprido","longo"},{"Franja","bob"},{"Rabo de cavalo","rabo"},{"Caracóis","caracois"},{"Afro","afro"},{"Coque","coque"}},
 BARB={{"Sem barba",""},{"Por fazer","-"},{"Bigode","bigode"},{"Bigode farto","farfalhudo"},{"Pera","pera"},{"Completa","completa"}},
 ROUM={{"Fato","fato"},{"Smoking","smoking"},{"T-shirt","tshirt"},{"Camisa","camisa"},{"Aos quadrados","xadrez"},{"Havaiana","florida"},{"Casaco","bomber"},{"Hoodie","hoodie"},{"Gola alta","gola"}},
 ROUF={{"Vestido","vestido"},{"Vestido florido","florido"},{"Fato","fato"},{"Blusa e saia","saia"},{"Bolinhas","bolas"},{"Gola alta","gola"},{"Hoodie","hoodie"},{"T-shirt","tshirt"}};
static const std::vector<uint32_t> PELES={0xf3cfb4,0xe9b894,0xdba37d,0xb97b52,0x8a5638,0x5e3826},CCAB={0x1c1412,0x3a2318,0x6b3517,0xb5421d,0xd9a552,0x9a9590,0xe07a9c,0x3f6fd8},CROU={0x23305e,0x1a1820,0xc2272d,0x2f5d46,0xe6e1d6,0x7a2bd0,0xe8a02c,0x25a5a0},COCU={0x22201f,0xc2272d,0x1c3f77},COLH={0x5a3a1e,0x4d7a44,0x4a86a8};
struct Visual{int f=0,pele=2,cab=0,ccab=1,barba=0,brincos=1,ocu=0,roupa=0,croupa=0,olhos=0;
  static constexpr int N=8;const std::vector<Op>&cabelos()const{return f?CABF:CABM;}const std::vector<Op>&roupas()const{return f?ROUF:ROUM;}
  void muda(int linha,int d){auto r=[&](int&v,int n){v=((v+d)%n+n)%n;};switch(linha){case 0:f=!f;cab=std::min(cab,(int)cabelos().size()-1);roupa=std::min(roupa,(int)roupas().size()-1);break;case 1:r(pele,(int)PELES.size());break;case 2:r(cab,(int)cabelos().size());break;case 3:r(ccab,(int)CCAB.size());break;case 4:if(f)r(brincos,2);else r(barba,(int)BARB.size());break;case 5:r(ocu,4);break;case 6:r(roupa,(int)roupas().size());break;case 7:r(croupa,(int)CROU.size());break;}}
  void sorte(uint32_t&s){auto a=[&](int n){s=s*1664525u+1013904223u;return(int)((s>>16)%n);};int g=f;*this={};f=g;pele=a((int)PELES.size());cab=a((int)cabelos().size());ccab=a((int)CCAB.size());barba=a(6);brincos=a(2);ocu=a(3)?0:1+a(3);roupa=a((int)roupas().size());croupa=a((int)CROU.size());olhos=a(3);}
};
enum Pose{RELAX,ANCA,ACENAR,CARTOES,BRACOS,FESTA,CRUZAR,BUZINA,PENSAR,APONTAR,LAMENTO,SEGURA};
enum Cara{NORMAL,FALA1,FALA2,GOZA,CHOQUE,RI,TRISTE};
struct Braco{V3 w,h,d,p;int mao;};
struct PoseDef{Braco r,l;};
static const V3 Z0{0,0,0};
static const PoseDef POSES[]={
 {{{-.31f,.86f,.07f},{-1,0,-.5f},Z0,{1,0,-.1f},0},{{.31f,.86f,.07f},{1,0,-.5f},Z0,{-1,0,-.1f},0}},
 {{{-.21f,.98f,.1f},{-1,0,-.4f},{.6f,-.5f,.4f},{.6f,.2f,-.7f},0},{{.33f,.87f,.08f},{1,0,-.5f},Z0,{-1,0,-.1f},0}},
 {{{-.42f,1.56f,.16f},{-1,-.6f,0},{-.12f,1,0},{.1f,0,1},1},{{.31f,.86f,.07f},{1,0,-.5f},Z0,{-1,0,-.1f},0}},
 {{{-.1f,1.12f,.3f},{-1,-.4f,-.2f},{.75f,.35f,.35f},{.2f,.6f,-.8f},4},{{.36f,1.17f,.33f},{1,-.7f,-.3f},{.45f,.5f,.75f},{-.35f,.85f,-.35f},1}},
 {{{-.5f,1.3f,.22f},{-.6f,-1,-.2f},{-.6f,.6f,.4f},{.1f,.8f,.6f},1},{{.5f,1.3f,.22f},{.6f,-1,-.2f},{.6f,.6f,.4f},{-.1f,.8f,.6f},1}},
 {{{-.36f,1.68f,.12f},{-1,-.2f,0},{-.1f,1,0},{.3f,0,1},2},{{.36f,1.68f,.12f},{1,-.2f,0},{.1f,1,0},{-.3f,0,1},2}},
 {{{.09f,1.13f,.215f},{-1,-.7f,.1f},{1,.15f,-.1f},{0,-.2f,-1},0},{{-.09f,1.18f,.255f},{1,-.7f,.1f},{-1,.15f,-.15f},{0,-.2f,-1},0}},
 {{{-.1f,.95f,.4f},{-1,-.4f,-.1f},{.1f,-.12f,1},{0,-1,0},1},{{.33f,.9f,.12f},{1,0,-.5f},Z0,{-1,0,-.1f},0}},
 {{{-.07f,1.4f,.24f},{-1,-.8f,.1f},{.15f,1,-.05f},{.2f,0,-1},3},{{-.04f,1.13f,.25f},{1,-.8f,0},{-1,.1f,0},{0,-.3f,-1},0}},
 {{{-.36f,1.42f,.3f},{-1,-.6f,0},{-.25f,.95f,.2f},{.3f,0,1},3},{{.1f,1.1f,.3f},{1,-.4f,-.2f},{-.75f,.3f,.35f},{-.2f,.6f,-.8f},4}},
 {{{-.2f,1.66f,.13f},{-1,-.2f,.1f},{.45f,.9f,-.1f},{.7f,-.2f,-.5f},1},{{.2f,1.66f,.13f},{1,-.2f,.1f},{-.45f,.9f,-.1f},{-.7f,-.2f,-.5f},1}},
 {{{-.2f,1.1f,.36f},{-1,-.6f,-.2f},{.1f,.3f,1},{.9f,.3f,0},1},{{.2f,1.1f,.36f},{1,-.6f,-.2f},{-.1f,.3f,1},{-.9f,.3f,0},1}}};
static const char*MAOS[]={"relax","aberta","punho","aponta","cartao"};
struct Boneco{
  Visual v;bool tony=false;Pose pose=RELAX;Cara cara=NORMAL;float nivel=-1;bool fala=false,cartao=false;V3 olha{0,0,0};// olha: x,y do olhar; z: inclinação
  V3 pos;float ry=0,salto=0;Braco a[2];float tp=0,pisca=2,vira=0;int boca=0;float tb=0;uint32_t s=1;V3 cab;bool novo=true;
  float al(){s=s*1664525u+1013904223u;return(float)(s>>8)/16777216.f;}
  void passo(float dt,float t){const PoseDef&p=POSES[pose];float k=novo?1:1-std::exp(-dt*9);const Braco*o[2]={&p.r,&p.l};for(int i=0;i<2;i++){a[i].w=mix(a[i].w,o[i]->w,k);a[i].h=mix(a[i].h,o[i]->h,k);V3 d=o[i]->d;if(comp(d)<.01f)d={i?.05f:-.05f,-1,.12f};a[i].d=mix(a[i].d,norm(d),k);a[i].p=mix(a[i].p,norm(o[i]->p),k);a[i].mao=o[i]->mao;}novo=false;
    pisca-=dt;if(pisca<-.11f)pisca=1.6f+al()*3.2f;tb-=dt;if(fala){if(tb<0){tb=nivel>=0?.055f:.07f+al()*.07f;boca=nivel>=0?(nivel<.028f?0:nivel<.085f?1:2):al()<.3f?0:al()<.55f?1:2;}}else boca=0;V3 alvo=olha;if(fala){alvo.x+=.10f*std::sin(t*1.7f);alvo.y+=.07f*std::sin(t*3.1f);}cab=mix(cab,alvo,1-std::exp(-dt*7));}
  static V3 ik(V3 S,V3 W,float l1,float l2,V3 h,V3&E){V3 d=W-S;float L=std::min(comp(d),(l1+l2)*.995f);d=norm(d);V3 W2=S+d*L;float A=(l1*l1-l2*l2+L*L)/(2*L),H=std::sqrt(std::max(0.f,l1*l1-A*A));V3 p=norm(h-d*dot(h,d));E=S+d*A+p*H;return W2;}
  void desenha(Quadro&q,Modelos&m,float t,float esc=1.55f){int f=tony?0:v.f;float e=esc*(f?.95f:1);float fase=t+(tony?0:pos.x);
    M4 mundo=mover({pos.x,pos.y+salto,pos.z})*rodY(ry)*escala(e);float resp=std::sin(fase*1.9f);V3 piv{0,1.0f,0};float inc=.012f*std::sin(fase*.9f)+(pose==FESTA?.05f*std::sin(t*9):0);M4 tr=mover(piv+V3{0,resp*.0025f,0})*rodY(.05f*std::sin(fase*.6f)+(fala?.05f*std::sin(t*2.3f):0))*rodZ(inc)*rodX(.01f*resp+(cara==TRISTE?.07f:0))*mover(piv*-1);
    Ossos o;auto poe=[&](int i,const M4&b){for(int r=0;r<3;r++)for(int c=0;c<4;c++)o.l[i][r][c]=b.m[r][c];};M4 I;poe(0,I);poe(1,tr);for(int i=6;i<10;i++)poe(i,I);M4 maos[2];
    for(int i=0;i<2;i++){float x=i?1.f:-1.f;V3 S=f?V3{.152f*x,1.375f,-.012f}:V3{.19f*x,1.375f,-.012f},E0=f?V3{.3355796f*x,1.2070342f,-.036208f}:V3{.3705452f*x,1.1918756f,-.0942731f},W0=f?V3{.5080367f*x,1.0492448f,-.012f}:V3{.54f*x,1.02f,-.012f};V3 w=a[i].w;w.y+=.006f*std::sin(fase*1.9f+i);if(fala&&pose!=CRUZAR&&pose!=ANCA&&pose!=RELAX){w.y+=.03f*std::sin(t*4.1f+i*1.7f);w.x+=.02f*std::sin(t*3.3f+i);}if(pose==ACENAR&&!i)w.x+=.05f*std::sin(t*8);if(pose==FESTA)w.y+=.04f*std::sin(t*9+i*2);
      V3 S1=ponto(tr,S),W1=ponto(tr,w),E1;W1=ik(S1,W1,f?.25f:.27f,f?.235f:.255f,direcao(tr,a[i].h),E1);M4 b1=mover(S1)*deAte(norm(E0-S),norm(E1-S1))*mover(S*-1),b2=mover(E1)*deAte(norm(W0-E0),norm(W1-E1))*mover(E0*-1);poe(2+i*2,b1);poe(3+i*2,b2);V3 Y=norm(comp(POSES[pose].r.d)<.01f||(i&&comp(POSES[pose].l.d)<.01f)?mix(W1-E1,direcao(tr,a[i].d),.1f):direcao(tr,a[i].d)),Z=direcao(tr,a[i].p);Z=norm(Z-Y*dot(Z,Y));maos[i]=base(cruz(Y,Z),Y,Z,W1);}
    int io=(int)q.ossos.size();q.ossos.push_back(o);V3 pc{0,1.47f,-.02f};M4 cb=tr*mover(pc)*rodY(cab.x*.55f)*rodX(-cab.y*.45f)*rodZ(cab.z)*mover(pc*-1);
    Cor pele=tony?hexLin(0xd99a72):hexLin(PELES[v.pele]),cabl=hexLin(CCAB[v.ccab]),rou=hexLin(CROU[v.croupa]),olh=hexLin(tony?0x4a7a8c:COLH[v.olhos]);if(tony)cabl=hexLin(0x35302e);auto semp=[](Cor c,float k){return Cor{c.r*k,c.g*k,c.b*k,1};};Cor ref=hexLin(0xf0c9ab);(void)ref;
    float pelo=0;int barb=tony?2:f?0:v.barba;if(barb>=1)pelo=barb==1?.5f:barb==2||barb==3?.18f:.55f;
    auto poeG=[&](const std::string&g,const M4&w,bool pelos,Cor extra=Cor{}){auto it=m.g.find(g);if(it==m.g.end())return;for(auto&p:it->second){Desenho d;d.malha=p.malha;d.tex=p.tex;d.flags=p.fl;d.w=w;d.rugoso=p.rug;d.metal=p.metal;d.emite=p.emi;d.ossos=pelos?io:-1;d.sombra=!(p.fl&F_LISO);switch(p.slot){case 1:d.cor=pele;d.pelo=pelo;d.corPelo=Cor{mix(.35f,cabl.r*2,.35f),mix(.33f,cabl.g*2,.35f),mix(.33f,cabl.b*2,.35f),1};break;case 2:d.cor=cabl;break;case 3:d.cor=rou;break;case 4:d.cor=olh;break;case 5:d.cor=Cor{mix(cabl.r,pele.r,.45f),mix(cabl.g,pele.g,.45f),mix(cabl.b,pele.b,.45f),1};break;case 6:d.cor=extra;break;default:break;}q.d.push_back(d);}};
    std::string s=f?"f":"m";poeG(tony?"roupa_tony":"roupa_"+s+"_"+v.roupas()[v.roupa].id,mundo,true);M4 mc=mundo*cb;int c=cara;if(fala)c=boca;poeG("cara_"+s+"_"+std::to_string(c),mc,false);if(pisca<0&&c!=CHOQUE)poeG("pisca_"+s,mc,false);
    if(tony){Cor g=cabl;cabl=hexLin(0x808080);poeG("cabelo_tony",mc,false);cabl=g;}else poeG("cabelo_"+s+"_"+v.cabelos()[v.cab].id,mc,false);if(barb>=2)poeG(std::string("barba_")+(tony?"bigode":BARB[barb].id)+"_"+std::to_string(c),mc,false);if(!tony&&v.ocu)poeG("oculos_"+s,mc,false,hexLin(COCU[v.ocu-1]));if(f&&v.brincos)poeG("brincos_f",mc,false);
    for(int x=-1;x<=1;x+=2){M4 ol=mc*mover({x*.295f*.179f,1.66f+.04f*.179f,.012f+.475f*.179f})*rodY(lim(cab.x*.75f+olha.x*.25f,-.6f,.6f))*rodX(lim(-cab.y*.5f,-.3f,.3f));poeG("iris",ol,false);}
    for(int i=0;i<2;i++)poeG("mao_"+s+"_"+MAOS[a[i].mao]+(i?"_l":"_r"),mundo*maos[i],false);
    if(cartao&&pose==CARTOES)poeG("cartao",mundo*tr*mover(a[0].w+V3{.08f,.115f,.03f})*rodX(-.35f)*rodY(-.15f)*rodZ(-.12f),false);(void)semp;}
};
