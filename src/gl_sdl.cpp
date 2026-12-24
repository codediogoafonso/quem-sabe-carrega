// Versão de computador com SDL2 e OpenGL 3.3 (usada também para testes automáticos).
#include "base.h"
#define GL_GLEXT_PROTOTYPES
#include <SDL2/SDL.h>
#include <SDL2/SDL_opengl.h>
#include <SDL2/SDL_opengl_glext.h>
#include <cstdio>
#include <fstream>
static const char*CAB="#version 330 core\n";
static const char*VS=R"(
layout(location=0) in vec3 aP;layout(location=1) in vec4 aN;layout(location=2) in vec4 aC;layout(location=3) in vec2 aU;layout(location=4) in uvec4 aO;
uniform mat4 VP,LVP,W;uniform vec4 Olho,Cor,P,P2;uniform vec4 Osso[30];
out vec3 vW,vN,vC;out vec2 vU;out vec4 vL;out float vF;
void main(){int f=int(P.w+.5);vec3 p=aP,n=aN.xyz;
 if(P2.z>.5){vec3 q=vec3(0),m=vec3(0);for(int k=0;k<2;k++){int b=int(k==0?aO.x:aO.y)*3;float w=float(k==0?aO.z:aO.w)/255.;q+=w*vec3(dot(Osso[b],vec4(p,1)),dot(Osso[b+1],vec4(p,1)),dot(Osso[b+2],vec4(p,1)));m+=w*vec3(dot(Osso[b].xyz,n),dot(Osso[b+1].xyz,n),dot(Osso[b+2].xyz,n));}p=q;n=m;}
 vec4 w=W*vec4(p,1);if((f&32)!=0)w.y+=.07*max(0.,sin(Olho.w*(3.+fract(aU.x*7.)*2.)+aU.x*9.))*P2.y;
 vW=w.xyz;vN=(f&8)!=0?n:mat3(W)*n;vC=aC.rgb*aC.rgb*2.;vU=aU;vF=float(aO.x);gl_Position=VP*w;if((f&8)!=0){gl_Position.xy+=aU*P2.xy;}
 vL=LVP*w;gl_Position.z=gl_Position.z*2.-gl_Position.w;}
)";
static const char*FS=R"(
in vec3 vW,vN,vC;in vec2 vU;in vec4 vL;in float vF;out vec4 o;
uniform vec4 Olho,Cor,P,P2,Pelo;uniform sampler2D Tex;uniform sampler2DShadow Som;uniform int temTex;
vec3 aces(vec3 c){c*=.95/.6;mat3 a=mat3(.59719,.076,.0284,.35458,.90834,.13383,.04823,.01566,.83777),b=mat3(1.60475,-.10208,-.00327,-.53108,1.10813,-.07276,-.07367,-.00605,1.07602);c=a*c;c=(c*(c+.0245786)-.000090537)/(c*(.983729*c+.4329510)+.238081);return clamp(b*c,0.,1.);}
vec3 luz(vec3 N,vec3 V,vec3 L,vec3 c,vec3 alb,vec3 f0,float r){float nl=max(dot(N,L),0.);vec3 H=normalize(L+V);float a=max(r*r,.02),nh=max(dot(N,H),0.),d=nh*nh*(a*a-1.)+1.;float s=min(a*a/(3.14159*d*d)*.25,6.);return c*nl*(alb*.3183+f0*s);}
void main(){int f=int(P.w+.5);
 if((f&8)!=0){float d=length(vN.xy);float g=max(0.,1.-d);g=g*g*g*.6;float l=.55+.45*step(.5,fract((Olho.w*2.2-vF)/4.));o=vec4(vec3(1.,.72,.34)*g*l*Cor.a,0);return;}
 vec3 alb=vC*Cor.rgb;alb*=mix(vec3(1),Pelo.rgb,clamp(vU.x*Pelo.a,0.,1.));
 if(temTex!=0){vec4 t=texture(Tex,vU);alb=t.rgb*Cor.rgb*((f&4)!=0?.8:1.);}
 vec3 c;if((f&1)!=0){o=vec4(pow(alb*Cor.a*.16,vec3(1./2.2)),0);return;}
 if((f&4)!=0)c=alb;else{
 vec3 N=normalize(vN),V=normalize(Olho.xyz-vW);if((f&16)!=0&&dot(N,V)<0.)N=-N;
 vec3 q=vL.xyz/vL.w;q.xy=q.xy*.5+.5;float s=0.;for(int i=-1;i<=1;i++)for(int j=-1;j<=1;j++)s+=texture(Som,vec3(q.xy+vec2(i,j)/2048.*1.3,q.z-.0012));s/=9.;if(any(lessThan(q.xy,vec2(0)))||any(greaterThan(q.xy,vec2(1))))s=1.;
 float r=P.x;vec3 f0=mix(vec3(.04),alb,P.y);vec3 di=alb*(1.-P.y);
 c=luz(N,V,normalize(vec3(-4,10,10)),vec3(1.2,1.1,1.0)*s,di,f0,r);
 c+=luz(N,V,normalize(vec3(-1.5,4,9)),vec3(1.05,.97,.89)*mix(.6,1.,s),di,f0,r);
 c+=luz(N,V,normalize(vec3(3,1.5,8)),vec3(.68,.61,.57),di,f0,r);
 vec3 a=vec3(-6,4,-2)-vW,b=vec3(6,4,-2)-vW;c+=luz(N,V,normalize(a),vec3(1.,.06,.36)*8./(1.+dot(a,a)),di,f0,r);c+=luz(N,V,normalize(b),vec3(.03,.62,.8)*8./(1.+dot(b,b)),di,f0,r);
 vec3 h=mix(vec3(.10,.03,.16),vec3(.62,.42,1.05),N.y*.5+.5);c+=h*di*.42;float fr=pow(1.-max(dot(N,V),0.),4.);c+=vec3(.55,.45,.9)*fr*.16*(1.-r*.6)*mix(.4,1.,s);
 float e=P.z;if((f&2)!=0)e*=.35+.65*step(.5,fract((Olho.w*2.2-vU.x)/4.));c+=alb*e;}
 float fo=clamp((length(Olho.xyz-vW)-16.)/26.,0.,1.);c=mix(c,vec3(.023,.005,.098),fo);
 o=vec4(pow(aces(c),vec3(1./2.2)),1);}
)";
static const char*VU=R"(
layout(location=0) in vec4 aP;layout(location=1) in vec2 aU;layout(location=2) in vec4 aC;layout(location=3) in vec4 aR;layout(location=4) in float aM;
out vec2 vU;out vec4 vC,vR;flat out float vM;void main(){vU=aU;vC=aC;vR=aR;vM=aM;gl_Position=vec4(aP.xy,0,aP.w);}
)";
static const char*FU=R"(
in vec2 vU;in vec4 vC,vR;flat in float vM;out vec4 o;uniform sampler2D Tex;
void main(){float a=1.;if(vM<.5){vec2 q=abs(vU)-vR.xy+vR.z;float d=length(max(q,0.))+min(max(q.x,q.y),0.)-vR.z;float w=max(fwidth(d),.0001);a=clamp(.5-d/w,0.,1.);if(vR.w>0.)a*=clamp(.5+(d+vR.w)/w,0.,1.);}
 else if(vM<1.5){float d=texture(Tex,vU).r-.5;a=clamp(d*16./max(fwidth(vU.x)*2048.,.0001)+.5,0.,1.);}
 else{float r=length(vU),w=fwidth(r);a=clamp(.5-(abs(r-vR.x)-vR.y)/w,0.,1.);float g=atan(vU.x,-vU.y)/6.2831853;g=g<0.?g+1.:g;a*=step(g,vR.z);}
 o=vec4(vC.rgb,vC.a*a);}
)";
static GLuint prog(const char*v,const char*f){auto c=[](GLenum t,const char*s){GLuint h=glCreateShader(t);const char*q[2]={CAB,s};glShaderSource(h,2,q,0);glCompileShader(h);GLint ok;glGetShaderiv(h,GL_COMPILE_STATUS,&ok);if(!ok){char b[2000];glGetShaderInfoLog(h,2000,0,b);printf("%s\n",b);exit(1);}return h;};GLuint p=glCreateProgram();glAttachShader(p,c(GL_VERTEX_SHADER,v));glAttachShader(p,c(GL_FRAGMENT_SHADER,f));glLinkProgram(p);return p;}
struct Mal{GLuint vao,vb,ib;int n;GLenum t;};
struct PC:Plataforma{std::vector<Mal> ms;std::vector<GLuint> ts;std::string pasta;
  std::vector<uint8_t> abre(const std::string&c){std::ifstream f(c,std::ios::binary);return{std::istreambuf_iterator<char>(f),{}};}
  std::vector<uint8_t> le(const std::string&n)override{return abre(pasta+"dados/"+n);}
  std::vector<uint8_t> leGuardado(const std::string&n)override{return abre(pasta+n);}
  void guarda(const std::string&n,const std::vector<uint8_t>&d)override{std::ofstream f(pasta+n,std::ios::binary);f.write((const char*)d.data(),d.size());}
  int malha(const Vtx*v,int n,const void*i,int ni,bool g)override{Mal m;m.n=ni;m.t=g?GL_UNSIGNED_INT:GL_UNSIGNED_SHORT;glGenVertexArrays(1,&m.vao);glBindVertexArray(m.vao);glGenBuffers(1,&m.vb);glBindBuffer(GL_ARRAY_BUFFER,m.vb);glBufferData(GL_ARRAY_BUFFER,n*28,v,GL_STATIC_DRAW);glGenBuffers(1,&m.ib);glBindBuffer(GL_ELEMENT_ARRAY_BUFFER,m.ib);glBufferData(GL_ELEMENT_ARRAY_BUFFER,ni*(g?4:2),i,GL_STATIC_DRAW);
    glVertexAttribPointer(0,3,GL_FLOAT,0,28,(void*)0);glVertexAttribPointer(1,4,GL_BYTE,1,28,(void*)12);glVertexAttribPointer(2,4,GL_UNSIGNED_BYTE,1,28,(void*)16);glVertexAttribPointer(3,2,GL_HALF_FLOAT,0,28,(void*)20);glVertexAttribIPointer(4,4,GL_UNSIGNED_BYTE,28,(void*)24);for(int k=0;k<5;k++)glEnableVertexAttribArray(k);ms.push_back(m);return(int)ms.size()-1;}
  int textura(int w,int h,const uint8_t*d,bool r8)override{GLuint t;glGenTextures(1,&t);glBindTexture(GL_TEXTURE_2D,t);glPixelStorei(GL_UNPACK_ALIGNMENT,1);glTexImage2D(GL_TEXTURE_2D,0,r8?GL_R8:GL_SRGB8_ALPHA8,w,h,0,r8?GL_RED:GL_RGBA,GL_UNSIGNED_BYTE,d);if(!r8)glGenerateMipmap(GL_TEXTURE_2D);glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,r8?GL_LINEAR:GL_LINEAR_MIPMAP_LINEAR);glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_LINEAR);ts.push_back(t);return(int)ts.size()-1;}
  GLuint p3,pu,fbo,som,vaou,vbu;
  void inicia(){p3=prog(VS,FS);pu=prog(VU,FU);glGenFramebuffers(1,&fbo);glGenTextures(1,&som);glBindTexture(GL_TEXTURE_2D,som);glTexImage2D(GL_TEXTURE_2D,0,GL_DEPTH_COMPONENT24,2048,2048,0,GL_DEPTH_COMPONENT,GL_FLOAT,0);glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_COMPARE_MODE,GL_COMPARE_REF_TO_TEXTURE);glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_LINEAR);glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_LINEAR);glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_S,GL_CLAMP_TO_EDGE);glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_T,GL_CLAMP_TO_EDGE);glBindFramebuffer(GL_FRAMEBUFFER,fbo);glFramebufferTexture2D(GL_FRAMEBUFFER,GL_DEPTH_ATTACHMENT,GL_TEXTURE_2D,som,0);glDrawBuffer(GL_NONE);glReadBuffer(GL_NONE);
    glGenVertexArrays(1,&vaou);glBindVertexArray(vaou);glGenBuffers(1,&vbu);glBindBuffer(GL_ARRAY_BUFFER,vbu);int of=0,tam[]={4,2,4,4,1};for(int i=0;i<5;i++){glVertexAttribPointer(i,tam[i],GL_FLOAT,0,sizeof(VtxUI),(void*)(size_t)(of*4));glEnableVertexAttribArray(i);of+=tam[i];}}
  void desenha(Quadro&q,int w,int h){glUseProgram(p3);auto u=[&](const char*n){return glGetUniformLocation(p3,n);};
    glUniform1i(u("Tex"),0);glUniform1i(u("Som"),1);glUniformMatrix4fv(u("LVP"),1,GL_TRUE,&q.luz.m[0][0]);glUniform4f(u("Olho"),q.olho.x,q.olho.y,q.olho.z,q.t);
    GLint lW=u("W"),lC=u("Cor"),lP=u("P"),lP2=u("P2"),lO=u("Osso"),lB=u("Pelo"),lT=u("temTex");
    auto passe=[&](bool somb,bool soma){int uo=-2;for(auto&d:q.d){bool ad=(d.flags&(F_SOMA|F_BRILHO))!=0;if(ad!=soma)continue;if(somb&&(!d.sombra||ad))continue;auto&m=ms[d.malha];glUniformMatrix4fv(lW,1,GL_TRUE,&d.w.m[0][0]);if(d.ossos>=0&&d.ossos!=uo){glUniform4fv(lO,30,&q.ossos[d.ossos].l[0][0][0]);uo=d.ossos;}glUniform4f(lP2,(d.flags&F_BRILHO)?q.px:1,(d.flags&F_BRILHO)?q.py:d.metal>5?0:1,d.ossos>=0?1:0,1);
      glUniform4f(lC,d.cor.r,d.cor.g,d.cor.b,d.cor.a);glUniform4f(lP,d.rugoso,d.metal,d.emite,(float)d.flags);glUniform4f(lB,d.corPelo.r,d.corPelo.g,d.corPelo.b,d.pelo);glUniform1i(lT,d.tex>=0);if(d.tex>=0){glActiveTexture(GL_TEXTURE0);glBindTexture(GL_TEXTURE_2D,ts[d.tex]);}glBindVertexArray(m.vao);glDrawElements(GL_TRIANGLES,m.n,m.t,0);}};
    glEnable(GL_DEPTH_TEST);glDepthMask(1);glDisable(GL_BLEND);glDisable(GL_CULL_FACE);
    glBindFramebuffer(GL_FRAMEBUFFER,fbo);glViewport(0,0,2048,2048);glClear(GL_DEPTH_BUFFER_BIT);glActiveTexture(GL_TEXTURE1);glBindTexture(GL_TEXTURE_2D,0);glEnable(GL_POLYGON_OFFSET_FILL);glPolygonOffset(2,3);glUniformMatrix4fv(u("VP"),1,GL_TRUE,&q.luz.m[0][0]);passe(true,false);glDisable(GL_POLYGON_OFFSET_FILL);
    glBindFramebuffer(GL_FRAMEBUFFER,0);glViewport(0,0,w,h);glClearColor(.08f,.03f,.18f,1);glClear(GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT);glActiveTexture(GL_TEXTURE1);glBindTexture(GL_TEXTURE_2D,som);glUniformMatrix4fv(u("VP"),1,GL_TRUE,&q.vp.m[0][0]);passe(false,false);glEnable(GL_BLEND);glBlendFunc(GL_ONE,GL_ONE);glDepthMask(0);passe(false,true);
    glDisable(GL_DEPTH_TEST);glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);glUseProgram(pu);glActiveTexture(GL_TEXTURE0);glBindTexture(GL_TEXTURE_2D,ts[0]);glBindVertexArray(vaou);glBindBuffer(GL_ARRAY_BUFFER,vbu);glBufferData(GL_ARRAY_BUFFER,q.ui.size()*sizeof(VtxUI),q.ui.data(),GL_STREAM_DRAW);glDrawArrays(GL_TRIANGLES,0,(GLsizei)q.ui.size());glDepthMask(1);}
  void foto(const char*n,int w,int h){std::vector<uint8_t> b(w*h*3);glPixelStorei(GL_PACK_ALIGNMENT,1);glReadPixels(0,0,w,h,GL_RGB,GL_UNSIGNED_BYTE,b.data());std::ofstream f(n,std::ios::binary);f<<"P6\n"<<w<<" "<<h<<"\n255\n";for(int y=h-1;y>=0;y--)f.write((char*)&b[y*w*3],w*3);}
};
static uint32_t teclado(int j){const Uint8*k=SDL_GetKeyboardState(0);struct T{int s;uint32_t b;};static const T a[2][11]={{{SDL_SCANCODE_1,B_X},{SDL_SCANCODE_2,B_Y},{SDL_SCANCODE_3,B_A},{SDL_SCANCODE_4,B_B},{SDL_SCANCODE_SPACE,B_BUZZ},{SDL_SCANCODE_W,B_CIMA},{SDL_SCANCODE_S,B_BAIXO},{SDL_SCANCODE_A,B_ESQ},{SDL_SCANCODE_D,B_DIR},{SDL_SCANCODE_ESCAPE,B_START},{SDL_SCANCODE_BACKSPACE,B_BACK}},{{SDL_SCANCODE_7,B_X},{SDL_SCANCODE_8,B_Y},{SDL_SCANCODE_9,B_A},{SDL_SCANCODE_0,B_B},{SDL_SCANCODE_RETURN,B_BUZZ},{SDL_SCANCODE_UP,B_CIMA},{SDL_SCANCODE_DOWN,B_BAIXO},{SDL_SCANCODE_LEFT,B_ESQ},{SDL_SCANCODE_RIGHT,B_DIR},{SDL_SCANCODE_ESCAPE,B_START},{SDL_SCANCODE_BACKSPACE,B_BACK}}};uint32_t r=0;for(auto&t:a[j])if(k[t.s])r|=t.b;return r;}
int main(int argc,char**argv){std::string cena;float quando=2;const char*saida=0,*filme=0;int W=1280,H=720,simula=0,caos=0;for(int i=1;i<argc;i++){std::string a=argv[i];if(a=="--cena")cena=argv[++i];else if(a=="--t")quando=(float)atof(argv[++i]);else if(a=="--filme")filme=argv[++i];else if(a=="--caos")caos=atoi(argv[++i]);else if(a=="--simula")simula=atoi(argv[++i]);else if(a=="--foto")saida=argv[++i];else if(a=="--tam"){W=atoi(argv[++i]);H=atoi(argv[++i]);}}
  if(caos){struct Nada:PC{int malha(const Vtx*,int,const void*,int,bool)override{return 0;}int textura(int,int,const uint8_t*,bool)override{return 0;}std::map<std::string,std::vector<uint8_t>> f;std::vector<uint8_t> leGuardado(const std::string&n)override{return f[n];}void guarda(const std::string&n,const std::vector<uint8_t>&d)override{f[n]=d;}};Nada n;char*b=SDL_GetBasePath();n.pasta=b?b:"";uint32_t r=caos;auto al=[&](int k){r=r*1664525u+1013904223u;return(int)((r>>16)%k);};int fins=0;std::vector<float> s(3200);Quadro q;for(int v=0;v<4;v++){Jogo*g=criaJogo(&n);sementeJogo(g,caos+v);Comando c[MAX_COMANDOS];bool ant=false;for(int i=0;i<30*60*20;i++){for(int k=0;k<2;k++){static const uint32_t bs[]={B_A,B_A,B_A,B_B,B_X,B_Y,B_BUZZ,B_BUZZ,B_CIMA,B_BAIXO,B_ESQ,B_DIR,B_BACK};c[k].b=al(9)?0:bs[al(13)];if(!al(4000))c[k].b=B_START;}q.limpa();passoJogo(g,1/30.f,c,1.777f,q);somJogo(g,s.data(),1600);for(float x:s)if(!(x>-1.01f&&x<1.01f)){printf("som invalido\n");return 1;}for(auto&v2:q.ui)if(!(v2.p[0]>-90&&v2.p[0]<90)){printf("ui invalida\n");return 1;}bool ac=acabou(g);if(ac&&!ant)fins++;ant=ac;}std::string a,b2;jogadoresJogo(g,a,b2);printf("sessao %d: %d fins de jogo, nomes [%s] [%s], %s\n",v,fins,a.c_str(),b2.c_str(),resumo(g).c_str());}return 0;}
  if(simula){struct Nada:PC{int malha(const Vtx*,int,const void*,int,bool)override{return 0;}int textura(int,int,const uint8_t*,bool)override{return 0;}void guarda(const std::string&,const std::vector<uint8_t>&)override{}};Nada n;char*b=SDL_GetBasePath();n.pasta=b?b:"";for(int k=0;k<simula;k++){Jogo*g=criaJogo(&n);sementeJogo(g,k*7919+1);demoJogo(g,"cpu");Quadro q;Comando c[MAX_COMANDOS];float t=0;std::vector<float> s(3200);for(;t<1500&&!acabou(g);t+=1/30.f){q.limpa();passoJogo(g,1/30.f,c,1.777f,q);somJogo(g,s.data(),1600);for(float x:s)if(!(x>-1.01f&&x<1.01f)){printf("som invalido\n");return 1;}for(auto&v:q.ui)if(!(v.p[0]>-90&&v.p[0]<90)){printf("ui invalida\n");return 1;}}printf("partida %d: %s em %.0f s, %s\n",k,acabou(g)?"terminou":"PRESA",t,resumo(g).c_str());}return 0;}
  SDL_Init(SDL_INIT_VIDEO|SDL_INIT_GAMECONTROLLER|(saida||filme?0:SDL_INIT_AUDIO));SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION,3);SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION,3);SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK,SDL_GL_CONTEXT_PROFILE_CORE);SDL_GL_SetAttribute(SDL_GL_MULTISAMPLEBUFFERS,1);SDL_GL_SetAttribute(SDL_GL_MULTISAMPLESAMPLES,4);SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE,24);
  SDL_Window*j=SDL_CreateWindow("Quem sabe, carrega!",SDL_WINDOWPOS_CENTERED,SDL_WINDOWPOS_CENTERED,W,H,SDL_WINDOW_OPENGL|(saida?0:SDL_WINDOW_RESIZABLE));if(!j){SDL_GL_SetAttribute(SDL_GL_MULTISAMPLEBUFFERS,0);SDL_GL_SetAttribute(SDL_GL_MULTISAMPLESAMPLES,0);j=SDL_CreateWindow("Quem sabe, carrega!",SDL_WINDOWPOS_CENTERED,SDL_WINDOWPOS_CENTERED,W,H,SDL_WINDOW_OPENGL);}if(!j||!SDL_GL_CreateContext(j)){printf("%s\n",SDL_GetError());return 1;}SDL_GL_SetSwapInterval(1);
  PC pc;char*bp=SDL_GetBasePath();pc.pasta=bp?bp:"";pc.inicia();Jogo*g=criaJogo(&pc);Quadro q;Comando c[MAX_COMANDOS];
  if(filme){demoJogo(g,cena.c_str());std::string b=filme;std::ofstream v(b+".rgb",std::ios::binary),z(b+".f32",std::ios::binary);std::vector<uint8_t> x(W*H*3);std::vector<float> o(3200);for(float t=0;t<quando;t+=1/30.f){q.limpa();passoJogo(g,1/30.f,c,(float)W/H,q);pc.desenha(q,W,H);glPixelStorei(GL_PACK_ALIGNMENT,1);glReadPixels(0,0,W,H,GL_RGB,GL_UNSIGNED_BYTE,x.data());for(int y=H-1;y>=0;y--)v.write((char*)&x[y*W*3],W*3);somJogo(g,o.data(),1600);z.write((char*)o.data(),12800);}return 0;}
  if(saida){if(!cena.empty())demoJogo(g,cena.c_str());c[0].ligado=c[1].ligado=true;for(float t=0;t<quando;t+=1/30.f){q.limpa();passoJogo(g,1/30.f,c,(float)W/H,q);}pc.desenha(q,W,H);glFinish();pc.foto(saida,W,H);return 0;}
  SDL_AudioSpec a{};a.freq=48000;a.format=AUDIO_F32SYS;a.channels=2;a.samples=1024;a.userdata=g;a.callback=[](void*u,Uint8*s,int n){somJogo((Jogo*)u,(float*)s,n/8);};SDL_OpenAudio(&a,0);SDL_PauseAudio(0);
  SDL_GameController*gc[MAX_COMANDOS]={};Uint64 ant=SDL_GetPerformanceCounter();for(bool vivo=true;vivo;){SDL_Event e;while(SDL_PollEvent(&e)){if(e.type==SDL_QUIT)vivo=false;if(e.type==SDL_KEYDOWN&&e.key.keysym.sym==SDLK_F11)SDL_SetWindowFullscreen(j,SDL_GetWindowFlags(j)&SDL_WINDOW_FULLSCREEN_DESKTOP?0:SDL_WINDOW_FULLSCREEN_DESKTOP);}
    for(int i=0;i<MAX_COMANDOS;i++){if(gc[i]&&!SDL_GameControllerGetAttached(gc[i])){SDL_GameControllerClose(gc[i]);gc[i]=0;}if(!gc[i]&&i<SDL_NumJoysticks()&&SDL_IsGameController(i))gc[i]=SDL_GameControllerOpen(i);c[i].b=0;c[i].ligado=gc[i]!=0;if(gc[i]){auto z=[&](SDL_GameControllerButton b,uint32_t v){if(SDL_GameControllerGetButton(gc[i],b))c[i].b|=v;};z(SDL_CONTROLLER_BUTTON_A,B_A);z(SDL_CONTROLLER_BUTTON_B,B_B);z(SDL_CONTROLLER_BUTTON_X,B_X);z(SDL_CONTROLLER_BUTTON_Y,B_Y);z(SDL_CONTROLLER_BUTTON_DPAD_UP,B_CIMA);z(SDL_CONTROLLER_BUTTON_DPAD_DOWN,B_BAIXO);z(SDL_CONTROLLER_BUTTON_DPAD_LEFT,B_ESQ);z(SDL_CONTROLLER_BUTTON_DPAD_RIGHT,B_DIR);z(SDL_CONTROLLER_BUTTON_START,B_START);z(SDL_CONTROLLER_BUTTON_BACK,B_BACK);int x=SDL_GameControllerGetAxis(gc[i],SDL_CONTROLLER_AXIS_LEFTX),y=SDL_GameControllerGetAxis(gc[i],SDL_CONTROLLER_AXIS_LEFTY);if(x<-18000)c[i].b|=B_ESQ;if(x>18000)c[i].b|=B_DIR;if(y<-18000)c[i].b|=B_CIMA;if(y>18000)c[i].b|=B_BAIXO;if(SDL_GameControllerGetAxis(gc[i],SDL_CONTROLLER_AXIS_TRIGGERLEFT)>9000||SDL_GameControllerGetAxis(gc[i],SDL_CONTROLLER_AXIS_TRIGGERRIGHT)>9000)c[i].b|=B_BUZZ;}}
    for(int k=0;k<2;k++){c[6+k].b|=teclado(k);c[6+k].ligado=true;}
    Uint64 ag=SDL_GetPerformanceCounter();float dt=(float)((double)(ag-ant)/SDL_GetPerformanceFrequency());ant=ag;int w,h;SDL_GL_GetDrawableSize(j,&w,&h);q.limpa();passoJogo(g,std::min(dt,.05f),c,(float)w/h,q);pc.desenha(q,w,h);SDL_GL_SwapWindow(j);}
  SDL_Quit();return 0;}
