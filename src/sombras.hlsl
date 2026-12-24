// Os mesmos efeitos da versão OpenGL, escritos para DirectX 11.
cbuffer Q:register(b0){row_major float4x4 VP;row_major float4x4 LVP;float4 Olho;};
cbuffer D:register(b1){row_major float4x4 W;float4 Cor;float4 P;float4 P2;float4 Pelo;float4 Tx;};
cbuffer O:register(b2){float4 Osso[30];};
Texture2D Tex:register(t0);Texture2D<float> Som:register(t1);SamplerState Am:register(s0);SamplerComparisonState Ac:register(s1);
struct E3{float3 p:POSITION;float4 n:NORMAL;float4 c:COLOR;float2 u:TEXCOORD;uint4 o:BLENDINDICES;};
struct S3{float4 pos:SV_Position;float3 w:A;float3 n:B;float3 c:C;float2 u:D;float4 l:E;float f:F;};
S3 vs3(E3 e){int f=(int)(P.w+.5);float3 p=e.p,n=e.n.xyz;S3 s;
 if(P2.z>.5){float3 q=0,m=0;for(int k=0;k<2;k++){int b=(int)(k==0?e.o.x:e.o.y)*3;float w=(float)(k==0?e.o.z:e.o.w)/255.;q+=w*float3(dot(Osso[b],float4(p,1)),dot(Osso[b+1],float4(p,1)),dot(Osso[b+2],float4(p,1)));m+=w*float3(dot(Osso[b].xyz,n),dot(Osso[b+1].xyz,n),dot(Osso[b+2].xyz,n));}p=q;n=m;}
 float4 w=mul(W,float4(p,1));if((f&32)!=0)w.y+=.07*max(0.,sin(Olho.w*(3.+frac(e.u.x*7.)*2.)+e.u.x*9.))*P2.y;
 s.w=w.xyz;s.n=(f&8)!=0?n:mul((float3x3)W,n);s.c=e.c.rgb*e.c.rgb*2.;s.u=e.u;s.f=(float)e.o.x;s.pos=mul(VP,w);if((f&8)!=0)s.pos.xy+=e.u*P2.xy;s.l=mul(LVP,w);return s;}
float3 aces(float3 c){c*=.95/.6;c=mul(float3x3(.59719,.35458,.04823,.076,.90834,.01566,.0284,.13383,.83777),c);c=(c*(c+.0245786)-.000090537)/(c*(.983729*c+.4329510)+.238081);return saturate(mul(float3x3(1.60475,-.53108,-.07367,-.10208,1.10813,-.00605,-.00327,-.07276,1.07602),c));}
float3 luz(float3 N,float3 V,float3 L,float3 c,float3 alb,float3 f0,float r){float nl=max(dot(N,L),0.);float3 H=normalize(L+V);float a=max(r*r,.02),nh=max(dot(N,H),0.),d=nh*nh*(a*a-1.)+1.;float s=min(a*a/(3.14159*d*d)*.25,6.);return c*nl*(alb*.3183+f0*s);}
float4 fs3(S3 e):SV_Target{int f=(int)(P.w+.5);
 if((f&8)!=0){float d=length(e.n.xy);float g=max(0.,1.-d);g=g*g*g*.6;float l=.55+.45*step(.5,frac((Olho.w*2.2-e.f)/4.));return float4(float3(1.,.72,.34)*g*l*Cor.a,0);}
 float3 alb=e.c*Cor.rgb;alb*=lerp(float3(1,1,1),Pelo.rgb,saturate(e.u.x*Pelo.a));
 float4 t=Tex.Sample(Am,e.u);if(Tx.x>.5)alb=t.rgb*Cor.rgb*((f&4)!=0?.8:1.);
 if((f&1)!=0)return float4(pow(abs(alb*Cor.a*.16),1./2.2),0);
 float3 c;if((f&4)!=0)c=alb;else{
 float3 N=normalize(e.n),V=normalize(Olho.xyz-e.w);if((f&16)!=0&&dot(N,V)<0.)N=-N;
 float3 q=e.l.xyz/e.l.w;q.xy=float2(q.x*.5+.5,.5-q.y*.5);float s=0.;for(int i=-1;i<=1;i++)for(int j=-1;j<=1;j++)s+=Som.SampleCmpLevelZero(Ac,q.xy+float2(i,j)/2048.*1.3,q.z-.0012);s/=9.;if(any(q.xy<0)||any(q.xy>1))s=1.;
 float r=P.x;float3 f0=lerp(float3(.04,.04,.04),alb,P.y),di=alb*(1.-P.y);
 c=luz(N,V,normalize(float3(-4,10,10)),float3(1.2,1.1,1.0)*s,di,f0,r);
 c+=luz(N,V,normalize(float3(-1.5,4,9)),float3(1.05,.97,.89)*lerp(.6,1.,s),di,f0,r);
 c+=luz(N,V,normalize(float3(3,1.5,8)),float3(.68,.61,.57),di,f0,r);
 float3 a=float3(-6,4,-2)-e.w,b=float3(6,4,-2)-e.w;c+=luz(N,V,normalize(a),float3(1.,.06,.36)*8./(1.+dot(a,a)),di,f0,r);c+=luz(N,V,normalize(b),float3(.03,.62,.8)*8./(1.+dot(b,b)),di,f0,r);
 float3 h=lerp(float3(.10,.03,.16),float3(.62,.42,1.05),N.y*.5+.5);c+=h*di*.42;float fr=pow(1.-max(dot(N,V),0.),4.);c+=float3(.55,.45,.9)*fr*.16*(1.-r*.6)*lerp(.4,1.,s);
 float em=P.z;if((f&2)!=0)em*=.35+.65*step(.5,frac((Olho.w*2.2-e.u.x)/4.));c+=alb*em;}
 float fo=saturate((length(Olho.xyz-e.w)-16.)/26.);c=lerp(c,float3(.023,.005,.098),fo);return float4(pow(aces(c),1./2.2),1);}
struct EU{float4 p:POSITION;float2 u:TEXCOORD0;float4 c:COLOR;float4 r:TEXCOORD1;float m:TEXCOORD2;};
struct SU{float4 pos:SV_Position;float2 u:A;float4 c:B;float4 r:C;nointerpolation float m:D;};
SU vsu(EU e){SU s;s.pos=float4(e.p.xy,0,e.p.w);s.u=e.u;s.c=e.c;s.r=e.r;s.m=e.m;return s;}
float4 fsu(SU e):SV_Target{float a=1.;float2 du=fwidth(e.u);float t=Tex.SampleLevel(Am,e.u,0).r-.5;
 float2 q=abs(e.u)-e.r.xy+e.r.z;float d=length(max(q,0.))+min(max(q.x,q.y),0.)-e.r.z;float w=max(fwidth(d),.0001);float r=length(e.u),wr=max(fwidth(r),.0001);
 if(e.m<.5){a=saturate(.5-d/w);if(e.r.w>0.)a*=saturate(.5+(d+e.r.w)/w);}else if(e.m<1.5)a=saturate(t*16./max(du.x*2048.,.0001)+.5);
 else{a=saturate(.5-(abs(r-e.r.x)-e.r.y)/wr);float th=e.r.z*6.2831853,k=e.u.x*cos(th)+e.u.y*sin(th);float m1=step(0.,e.u.x),m2=step(k,0.);a*=e.r.z>.5?max(m1,m2):m1*m2;if(e.r.z>.999)a=saturate(.5-(abs(r-e.r.x)-e.r.y)/wr);}
 return float4(e.c.rgb,e.c.a*a);}
