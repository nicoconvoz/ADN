#define FI __attribute__((always_inline))
#ifdef MIDE
#define FN
#else
#define FN FI
#endif
#define E(i) e[(i)*64]
#define U int*F,int*N,__global long*h,__global const long*c,__global int*w
#define X F,N,h,c,w
#define HP(i) h[(long)(i)*64]
#define MX(a,b) MX_(a,b)
#define MX_(a,b) M##a##_##b
typedef int T0;typedef long U0;typedef long T1;typedef ulong U1;
#define Wb 1
#define M0_0 0
#define M0_1 1
#define M1_0 1
#define M0_2 2
#define M2_0 2
#define M0_4 4
#define M4_0 4
#define M0_8 8
#define M8_0 8
#define M1_1 1
#define M1_2 2
#define M1_4 4
#define M1_8 8
#define M2_1 2
#define M2_2 2
#define M2_4 4
#define M2_8 8
#define M4_1 4
#define M4_2 4
#define M4_4 4
#define M4_8 8
#define M8_1 8
#define M8_2 8
#define M8_4 8
#define M8_8 8
#define V(k) V_(W##k)
#define V_(a) V__(a)
#define V__(a) T##a
FI void ER(int v,int*F){if(!*F)*F=v;}
FN void WX(int k,int*F,int*N){if(!*F){*F=8;N[4]=k;}}
FI int TH(int4 l,long i,int*F){if((ulong)(i-1)<(ulong)l.y)return 1;ER(1,F);return 0;}
FI ulong CE(int g,int at,U){return (ulong)(g?c[at]:HP(at));}
FN int PR(int4*l,int n,int kept,int s,U){int t=N[2],x=(*l).x;if(n<=(*l).z)return 1;if((*l).z&&x+(*l).z*s==t)t=x;
 if(n>(N[3]-t)/s){ER(4,F);return 0;}if(t!=x)for(int k=0;k<kept*s;k++)HP(t+k)=HP(x+k);
 N[0]-=kept*s>>2;(*l).x=t;(*l).z=n;N[2]=t+n*s;return 1;}
FI int W(int cost,U){if(*F)return 1;N[0]-=cost;if(N[0]<-N[1]){ER(2,F);return 1;}return 0;}
FN void PJ(int4*l,int*F){if(((*l).w&2)||!(*l).y)ER(1,F);else (*l).y--;}
FN long IZ1(ulong a){return (long)a;}
FN long HI1(ulong a){return (long)a;}
FN ulong RD1(int s,int g,int at,int j,ulong z,U){return j<s?CE(g,at+j,X):z;}
FN void WR1(int at,ulong v,U){HP(at)=(long)v;}
FN long GI(int d,long p,long i,int*F){if((ulong)(i-1)>=(ulong)d){ER(1,F);return 0;}return p*d+i-1;}
FN int GZ(long i,int*F){if(i<1||i>0x3ffffff){ER(1,F);return 1;}return (int)i;}
FI long GT(long a,long b){long v=a*b;return v>0x3ffffff?0x4000000:v;}
FI long GV4(int4 d){return GT(GT(d.s0,d.s1),GT(d.s2,d.s3));}
FI long GV8(int8 d){return GT(GV4(d.lo),GV4(d.hi));}
FI long GV16(int16 d){return GT(GV8(d.lo),GV8(d.hi));}
FN long GH(long i,int r,int16 d,int*F){if(i<1||i>r){ER(1,F);return 0;}switch((int)i){case 1:return d.s0;case 2:return d.s1;case 3:return d.s2;case 4:return d.s3;
 case 5:return d.s4;case 6:return d.s5;case 7:return d.s6;case 8:return d.s7;case 9:return d.s8;case 10:return d.s9;case 11:return d.sa;case 12:return d.sb;
 case 13:return d.sc;case 14:return d.sd;case 15:return d.se;}return d.sf;}
#define GX(d,n) GX##n(d)
#define GX4(d) (int16)(d,(int4)(1),(int8)(1))
#define GX8(d) (int16)(d,(int8)(1))
#define GX16(d) (d)
FN void PE_(int4*l,long n,int kept,int s,U){if(n>0x3ffffff){ER(1,F);return;}if(!PR(l,(int)n,0,s,X))return;(*l).y=(int)n;(*l).w=kept|s<<4;}
#define LP(m,q,t) if(Q==0||Q==m)for(;;){if(Q==m)Q=0;N[0]-=q;if(N[0]<0){P=m;Q=-1;break;}if(*F||!(t))break;
#define LN(q,t) for(;;){if(W(q,X)||!(t))break;
#ifndef MIDE
FN long A1(long a,long b,int k,int*F,int*N){long r=(long)((ulong)a+(ulong)b);if(((a^r)&(b^r))<0)WX(k,F,N);return r;}
FN long S1(long a,long b,int k,int*F,int*N){long r=(long)((ulong)a-(ulong)b);if(((a^b)&(a^r))<0)WX(k,F,N);return r;}
FN long ML1_1(long a,long b,int k,int*F,int*N){long r=(long)((ulong)a*(ulong)b);if(mul_hi(a,b)!=(r>>63))WX(k,F,N);return r;}
FN long D1(long a,long b,int rest,int k,int*F,int*N){if(b==0){ER(1,F);return 0;}if(b==-1){if(rest)return 0;return S1(0,a,k,F,N);}
 if(a==(int)a&&b==(int)b)return rest?(int)a%(int)b:(int)a/(int)b;return rest?a%b:a/b;}
FN int A0(int a,int b,int k,int*F,int*N){int r=(int)((uint)a+(uint)b);if(((a^r)&(b^r))<0)WX(k,F,N);return r;}
FN int S0(int a,int b,int k,int*F,int*N){int r=(int)((uint)a-(uint)b);if(((a^b)&(a^r))<0)WX(k,F,N);return r;}
FN int ML0_0(int a,int b,int k,int*F,int*N){int r=(int)((uint)a*(uint)b);if(mul_hi(a,b)!=(r>>31))WX(k,F,N);return r;}
FN int D0(int a,int b,int rest,int k,int*F,int*N){if(b==0){ER(1,F);return 0;}if(b==-1){if(rest)return 0;return S0(0,a,k,F,N);}return rest?a%b:a/b;}
FN int NR1(long a,int k,int*F,int*N){if(a!=(int)a)WX(k,F,N);return (int)a;}
#define ML0_1(x,y,k,F,N) ((long)(int)(x)*(long)(int)(y))
#define ML1_0(x,y,k,F,N) NR1(ML1_1(x,y,k,F,N),k,F,N)
#define Q0(x,o,y) ((x)o(y))
#define C0_0(x,k) (x)
#define C0_1(x,k) ((long)(x))
#define C1_0(x,k) NR1(x,k,F,N)
#define ST0(p,v) E(p)=(long)(v);
#define LD0(p) ((int)E(p))
#define SE0(r) SE1(r)
#define I0(x) (x)
#define PB0 PB1
#define PZ0 PZ1
#define PG0 PG1
#define PC0 PC1
#define LR0(s,g,l,n,k,X_) LR1(s,g,l,n,k,F,N,h,c,w)
#define Q1(x,o,y) ((x)o(y))
#define C1_1(x,k) (x)
#define ST1(p,v) E(p)=(long)(v);
#define LD1(p) E(p)
#define SE1(r) ((long)(r)^20261229L)
#define I1(x) (x)
#if MAXW>1
FN int ZE1(ulong a){return a==0;}
FN int BL1(ulong a){return 64-(int)clz(a);}
FN ulong LO1(ulong a){return a;}
FN ulong WU1(ulong a){return a;}
FN ulong AC1(ulong a,ulong b,int*c){ulong r=a+b,s=r+(ulong)*c;*c=(r<a)|(s<r);return s;}
FN ulong SL1(ulong a,int n){return n>63?0:a<<n;}
FN ulong SR1(ulong a,int n){return n>63?0:a>>n;}
FN ulong DS1(ulong*a,ulong d,ulong r){ulong x=*a,q;if(x==0&&r==0)return 0;r=(r<<32)|(x>>32);q=r/d;r=r%d;r=(r<<32)|(x&0xffffffffUL);*a=(q<<32)|(r/d);return r%d;}
FN ulong2 MF1(ulong a,ulong b){return (ulong2)(a*b,mul_hi(a,b));}
FN ulong2 SM1(long a,long b){return (ulong2)((ulong)a*(ulong)b,(ulong)mul_hi(a,b));}
#define WIDE(Q,P) \
typedef ulong##Q U##Q;typedef ulong##Q T##Q;\
FN long HI##Q(U##Q a){return HI##P(a.hi);}\
FN int ZE##Q(U##Q a){return ZE##P(a.lo|a.hi);}\
FN int BL##Q(U##Q a){return ZE##P(a.hi)?BL##P(a.lo):64*P+BL##P(a.hi);}\
FN ulong LO##Q(U##Q a){return LO##P(a.lo);}\
FN U##Q WU##Q(ulong a){U##Q r=(U##Q)(0);r.lo=WU##P(a);return r;}\
FN U##Q AC##Q(U##Q a,U##Q b,int*c){U##Q r;r.lo=AC##P(a.lo,b.lo,c);r.hi=AC##P(a.hi,b.hi,c);return r;}\
FN U##Q NE##Q(U##Q a){int c=1;return AC##Q(~a,(U##Q)(0),&c);}\
FN U##Q SL##Q(U##Q a,int n){U##Q r;if(n==0)return a;if(n>=64*P){r.lo=(U##P)(0);r.hi=SL##P(a.lo,n-64*P);}else{r.lo=SL##P(a.lo,n);r.hi=SL##P(a.hi,n)|SR##P(a.lo,64*P-n);}return r;}\
FN U##Q SR##Q(U##Q a,int n){U##Q r;if(n==0)return a;if(n>=64*P){r.hi=(U##P)(0);r.lo=SR##P(a.hi,n-64*P);}else{r.hi=SR##P(a.hi,n);r.lo=SR##P(a.lo,n)|SL##P(a.hi,64*P-n);}return r;}\
FN ulong DS##Q(U##Q*a,ulong d,ulong r){U##P x=(*a).hi;r=DS##P(&x,d,r);(*a).hi=x;x=(*a).lo;r=DS##P(&x,d,r);(*a).lo=x;return r;}\
FN U##Q WD##Q(U##P a){U##Q r;r.lo=a;r.hi=(U##P)((ulong)(HI##P(a)>>63));return r;}\
FN int FI##Q(U##Q a){return ZE##P(a.hi^(U##P)((ulong)(HI##P(a.lo)>>63)));}\
FN long IZ##Q(U##Q a){return FI##Q(a)?IZ##P(a.lo):0;}\
FN U##P NR##Q(U##Q a,int k,int*F,int*N){if(!FI##Q(a))WX(k,F,N);return a.lo;}
#define WIDE2(Q,P,G) \
FN U##G MF##Q(U##Q a,U##Q b){U##G r,t;int c=0;U##Q p=MF##P(a.lo,b.hi);r.lo=MF##P(a.lo,b.lo);r.hi=MF##P(a.hi,b.hi);\
t=(U##G)(0);t.lo.hi=p.lo;t.hi.lo=p.hi;r=AC##G(r,t,&c);p=MF##P(a.hi,b.lo);t.lo.hi=p.lo;t.hi.lo=p.hi;c=0;return AC##G(r,t,&c);}\
FN U##G SM##Q(U##Q a,U##Q b){int s=(HI##Q(a)<0)!=(HI##Q(b)<0);if(HI##Q(a)<0)a=NE##Q(a);if(HI##Q(b)<0)b=NE##Q(b);{U##G r=MF##Q(a,b);return s?NE##G(r):r;}}\
FN U##Q A##Q(U##Q a,U##Q b,int k,int*F,int*N){int c=0;U##Q r=AC##Q(a,b,&c);if(((HI##Q(a)^HI##Q(r))&(HI##Q(b)^HI##Q(r)))<0)WX(k,F,N);return r;}\
FN U##Q S##Q(U##Q a,U##Q b,int k,int*F,int*N){int c=1;U##Q r=AC##Q(a,~b,&c);if(((HI##Q(a)^HI##Q(b))&(HI##Q(a)^HI##Q(r)))<0)WX(k,F,N);return r;}\
FN int CM##Q(U##Q a,U##Q b){int c=1;U##Q r=AC##Q(a,~b,&c);if(ZE##Q(r))return 0;if((HI##Q(a)<0)!=(HI##Q(b)<0))return HI##Q(a)<0?-1:1;return c?1:-1;}\
FN U##Q D##Q(U##Q a,U##Q b,int rest,int k,int*F,int*N){int sa=HI##Q(a)<0,sb=HI##Q(b)<0;U##Q q=(U##Q)(0),r,d;\
if(ZE##Q(b)){ER(1,F);return q;}if(sa)a=NE##Q(a);if(sb)b=NE##Q(b);\
if(BL##Q(b)<=32){q=a;r=WU##Q(DS##Q(&q,LO##Q(b),0));}\
else{int n=BL##Q(a)-BL##Q(b);r=a;if(n>=0){d=SL##Q(b,n);for(;n>=0;n--){int c=1;U##Q t=AC##Q(r,~d,&c);if(c)r=t;q=AC##Q(q,q,&c);d=SR##Q(d,1);}}}\
if(rest)return sa?NE##Q(r):r;if(sa!=sb)return NE##Q(q);if(HI##Q(q)<0)WX(k,F,N);return q;}\
FN ulong##Q RD##Q(int s,int g,int at,int j,ulong z,U){U##Q r;r.lo=RD##P(s,g,at,j,z,X);r.hi=RD##P(s,g,at,j+P,z,X);return r;}\
FN void WR##Q(int at,U##Q v,U){WR##P(at,v.lo,X);WR##P(at+P,v.hi,X);}
WIDE(2,1)
WIDE(4,2)
WIDE2(2,1,4)
#if MAXW>2
WIDE(8,4)
WIDE2(4,2,8)
#endif
#if MAXW>4
WIDE(16,8)
WIDE2(8,4,16)
#endif
#define Q2(x,o,y) (CM2(x,y)o 0)
#define I2(x) IZ2(x)
#define Q4(x,o,y) (CM4(x,y)o 0)
#define I4(x) IZ4(x)
#define Q8(x,o,y) (CM8(x,y)o 0)
#define I8(x) IZ8(x)
#define C1_2(x,k) WD2((ulong)(long)(x))
#define C0_2(x,k) C1_2(x,k)
#define C0_4(x,k) C1_4(x,k)
#define C0_8(x,k) C1_8(x,k)
#define C2_0(x,k) C1_0(C2_1(x,k),k)
#define C4_0(x,k) C1_0(C4_1(x,k),k)
#define C8_0(x,k) C1_0(C8_1(x,k),k)
#define C16_0(x,k) C1_0(C16_1(x,k),k)
#define ML0_2(x,y,k,F,N) C1_2(ML0_1(x,y,k,F,N),k)
#define ML0_4(x,y,k,F,N) C1_4(ML0_1(x,y,k,F,N),k)
#define ML0_8(x,y,k,F,N) C1_8(ML0_1(x,y,k,F,N),k)
#define ML2_0(x,y,k,F,N) C4_0(SM2(x,y),k)
#define ML4_0(x,y,k,F,N) C8_0(SM4(x,y),k)
#define ML8_0(x,y,k,F,N) C16_0(SM8(x,y),k)
#define C1_4(x,k) WD4(C1_2(x,k))
#define C1_8(x,k) WD8(C1_4(x,k))
#define C2_4(x,k) WD4(x)
#define C2_8(x,k) WD8(WD4(x))
#define C4_8(x,k) WD8(x)
#define C2_1(x,k) ((long)NR2(x,k,F,N))
#define C4_2(x,k) NR4(x,k,F,N)
#define C4_1(x,k) C2_1(C4_2(x,k),k)
#define C8_4(x,k) NR8(x,k,F,N)
#define C8_2(x,k) C4_2(C8_4(x,k),k)
#define C8_1(x,k) C4_1(C8_4(x,k),k)
#define C16_8(x,k) NR16(x,k,F,N)
#define C16_4(x,k) C8_4(C16_8(x,k),k)
#define C16_2(x,k) C8_2(C16_8(x,k),k)
#define C16_1(x,k) C8_1(C16_8(x,k),k)
#define C2_2(x,k) (x)
#define C4_4(x,k) (x)
#define C8_8(x,k) (x)
#define ML1_2(x,y,k,F,N) C2_2(SM1(x,y),k)
#define ML1_4(x,y,k,F,N) C2_4(SM1(x,y),k)
#define ML1_8(x,y,k,F,N) C2_8(SM1(x,y),k)
#define ML2_1(x,y,k,F,N) C4_1(SM2(x,y),k)
#define ML2_2(x,y,k,F,N) C4_2(SM2(x,y),k)
#define ML2_4(x,y,k,F,N) C4_4(SM2(x,y),k)
#define ML2_8(x,y,k,F,N) C4_8(SM2(x,y),k)
#define ML4_1(x,y,k,F,N) C8_1(SM4(x,y),k)
#define ML4_2(x,y,k,F,N) C8_2(SM4(x,y),k)
#define ML4_4(x,y,k,F,N) C8_4(SM4(x,y),k)
#define ML4_8(x,y,k,F,N) C8_8(SM4(x,y),k)
#define ML8_1(x,y,k,F,N) C16_1(SM8(x,y),k)
#define ML8_2(x,y,k,F,N) C16_2(SM8(x,y),k)
#define ML8_4(x,y,k,F,N) C16_4(SM8(x,y),k)
#define ML8_8(x,y,k,F,N) C16_8(SM8(x,y),k)
#define ST2(p,v) E((p)+0)=(long)(v).s0;E((p)+1)=(long)(v).s1;
#define LD2(p) (ulong2)((ulong)E((p)+0),(ulong)E((p)+1))
#define SE2(r) SE1((r).s0^(r).s1)
#define ST4(p,v) E((p)+0)=(long)(v).s0;E((p)+1)=(long)(v).s1;E((p)+2)=(long)(v).s2;E((p)+3)=(long)(v).s3;
#define LD4(p) (ulong4)((ulong)E((p)+0),(ulong)E((p)+1),(ulong)E((p)+2),(ulong)E((p)+3))
#define SE4(r) SE1((r).s0^(r).s1^(r).s2^(r).s3)
#define ST8(p,v) E((p)+0)=(long)(v).s0;E((p)+1)=(long)(v).s1;E((p)+2)=(long)(v).s2;E((p)+3)=(long)(v).s3;E((p)+4)=(long)(v).s4;E((p)+5)=(long)(v).s5;E((p)+6)=(long)(v).s6;E((p)+7)=(long)(v).s7;
#define LD8(p) (ulong8)((ulong)E((p)+0),(ulong)E((p)+1),(ulong)E((p)+2),(ulong)E((p)+3),(ulong)E((p)+4),(ulong)E((p)+5),(ulong)E((p)+6),(ulong)E((p)+7))
#define SE8(r) SE1((r).s0^(r).s1^(r).s2^(r).s3^(r).s4^(r).s5^(r).s6^(r).s7)
#endif
#define OP(f,k,i,x,y,j) OQ(f,k,MX(W##k,MX(W##i,W##j)),W##k,W##i,W##j,x,y)
#define OQ(f,k,m,a,b,d,x,y) OR(f,k,m,a,b,d,x,y)
#define OR(f,k,m,a,b,d,x,y) C##m##_##a(f##m(C##b##_##m(x,k),C##d##_##m(y,k),k,F,N),k)
#define A(k,i,x,y,j) OP(A,k,i,x,y,j)
#define S(k,i,x,y,j) OP(S,k,i,x,y,j)
#define DV(r,k,i,x,y,j) DQ(r,k,MX(W##k,MX(W##i,W##j)),W##k,W##i,W##j,x,y)
#define DQ(r,k,m,a,b,d,x,y) DR(r,k,m,a,b,d,x,y)
#define DR(r,k,m,a,b,d,x,y) C##m##_##a(D##m(C##b##_##m(x,k),C##d##_##m(y,k),r,k,F,N),k)
#define D(k,i,x,y,j) DV(0,k,i,x,y,j)
#define O(k,i,x,y,j) DV(1,k,i,x,y,j)
#define M(k,i,x,y,j) MQ(k,MX(W##i,W##j),W##k,W##i,W##j,x,y)
#define MQ(k,m,a,b,d,x,y) MR(k,m,a,b,d,x,y)
#define MR(k,m,a,b,d,x,y) ML##m##_##a(C##b##_##m(x,k),C##d##_##m(y,k),k,F,N)
#define Q(i,x,o,y,j) QQ(MX(W##i,W##j),W##i,W##j,x,o,y)
#define QQ(m,b,d,x,o,y) QR(m,b,d,x,o,y)
#define QR(m,b,d,x,o,y) Q##m(C##b##_##m(x,0),o,C##d##_##m(y,0))
#define TO(k,x,i) TQ(W##i,W##k,x,k)
#define TQ(b,a,x,k) TR(b,a,x,k)
#define TR(b,a,x,k) C##b##_##a(x,k)
#define IN(x,i) IQ(W##i,x)
#define IQ(a,x) IR(a,x)
#define IR(a,x) I##a(x)
#define LISTS(Q) \
FN U##Q LR##Q(int s,int g,int4 l,long i,int k,U){if(!TH(l,i,F))return (U##Q)(0);{int at=l.x+((int)i-1)*s;ulong z=s==1&&Q==1?0:(ulong)((long)CE(g,at+s-1,X)>>63);\
U##Q r=RD##Q(s,g,at,0,z,X);if(s>Q){for(int j=Q;j<s;j++)if(CE(g,at+j,X)!=z){WX(k,F,N);break;}if((HI##Q(r)>>63)!=(long)z)WX(k,F,N);}return r;}}\
FN void PB##Q(int4*l,U##Q v,U){int n=(*l).y;if((*l).w&2){ER(1,F);return;}if(n==(*l).z&&!PR(l,n?2*n:2,n,Q,X))return;WR##Q((*l).x+n*Q,v,X);(*l).y=n+1;}\
FN void PZ##Q(int4 l,long i,U##Q v,U){if(TH(l,i,F))WR##Q(l.x+((int)i-1)*Q,v,X);}\
FN void PG##Q(int4*l,long n,U##Q v,U){if(n<1||n>0x3ffffff){ER(1,F);return;}if(!PR(l,(int)n,0,Q,X))return;\
for(int k=0;k<(int)n;k++)WR##Q((*l).x+k*Q,v,X);N[0]-=(int)n*Q>>2;(*l).y=(int)n;(*l).w=2|Q<<4;}\
FN void PC##Q(int4*l,int4 s,int k,U){int n=s.y;if(!PR(l,n,0,Q,X))return;\
for(int j=0;j<n;j++)WR##Q((*l).x+j*Q,LR##Q(s.w>>4,s.w&1,s,j+1,k,X),X);N[0]-=n*Q>>2;(*l).y=n;(*l).w=(s.w&2)|Q<<4;}
LISTS(1)
#if MAXW>1
LISTS(2)
#endif
#if MAXW>2
LISTS(4)
#endif
#if MAXW>4
LISTS(8)
#endif
#define LG(k,g,l,x,i) LQ(W##k,g,l,IN(x,i),k)
#define LQ(a,g,l,n,k) LS(a,g,l,n,k)
#define LS(a,g,l,n,k) LY##a(LR##a(PY##a,g,l,n,k,X),k)
#define LO(k,l,x,i) LG(k,0,l,x,i)
#define LC(k,l,x,i) LG(k,1,l,x,i)
#define LB(k,l,x,i) LT(W##k,l,IN(x,i),k)
#define LT(a,l,n,k) LU(a,l,n,k)
#define LU(a,l,n,k) LY##a(LR##a(l.w>>4,l.w&1,l,n,k,X),k)
#define PN(k,l) PM(W##k,l)
#define PM(a,l) PM_(a,l)
#define PM_(a,l) {(*(l)).y=0;(*(l)).w=PY##a<<4;}
#define PB(k,l,x,i) PQ(PB,W##k,l,TO(k,x,i))
#define PQ(f,a,l,v) PO(f,a,l,v)
#define PO(f,a,l,v) f##a(l,(U##a)(v),X);
#define PZ(k,l,n,j,x,i) PT_(PZ,W##k,l,IN(n,j),TO(k,x,i))
#define PG(k,l,n,j,x,i) PT_(PG,W##k,l,IN(n,j),TO(k,x,i))
#define PT_(f,a,l,n,v) PU(f,a,l,n,v)
#define PU(f,a,l,n,v) f##a(l,n,(U##a)(v),X);
#define PC(k,l,s) PV(W##k,l,s,k)
#define PV(a,l,s,k) PW(a,l,s,k)
#define PW(a,l,s,k) PC##a(l,s,k,X);
#define PE(k,l,n,f) PE_(l,n,f,PX(W##k),X);
FN ulong GO(int4 l,U){ulong m=0;if(l.w>>4!=1)return ~0UL;for(int j=0;j<l.y;j++){long v=(long)CE(l.w&1,l.x+j,X);m|=(ulong)(v^(v>>63));}N[0]-=l.y;return m;}
FN int GM_(int4 a,int4 b,int f,int m,int n,U){if(*F||(long)f*n*7<=((long)f+n)*10)return 0;{ulong p=GO(a,X),q=GO(b,X);
 return p<0x7fffffffUL&&q<0x7fffffffUL&&(p+1)*(q+1)<=0x7fffffffffffffffUL/(ulong)m;}}
#define GM(a,b,f,m,n) GM_(a,b,f,m,n,X)
#define QD(k,g,a,o,b) {long q=0;for(int u=0;u<m;u++)q+=(long)(int)CE(g,a.x+y+u-1,X)*(int)CE(o,b.x+u*n+x-1,X);r=TO(k,q,0);}
#define LD(k,p) LV(W##k,p)
#define LV(a,p) LW(a,p)
#define LW(a,p) LD##a(p)
#define ST(k,p,v) SV(W##k,p,v)
#define SV(a,p,v) SW(a,p,v)
#define SW(a,p,v) ST##a(p,v)
#define SA(k) SX(W##k)
#define SX(a) SY(a)
#define SY(a) {ST##a(2,R)E(1)=SE##a(R);}
#define PL(k,p) (p+PX(W##k))
#define PX(a) PX_(a)
#define PX_(a) PY##a
#define PY0 1
#define PY1 1
#define PY2 2
#define PY4 4
#define PY8 8
#define LY0(x,k) NR1((long)(x),k,F,N)
#define LY1(x,k) ((long)(x))
#define LY2(x,k) (x)
#define LY4(x,k) (x)
#define LY8(x,k) (x)
#else
#pragma OPENCL EXTENSION cl_khr_fp64 : enable
FN double NT(int k,double v,U){double a=fabs(v);if(a>=1073741824.0){int n=a<4611686018427387904.0?1:a<8.5e37?2:a<2.89e76?4:a<3.35e153?8:16;if(w[k]<n)atomic_max(w+k,n);}return v;}
FN double DM(double a,double b,int*F){double q,r;if(b==0.0){ER(1,F);return 0.0;}q=trunc(a/b);r=fma(-q,b,a);
 if(r!=0.0&&(r<0.0)!=(a<0.0)){double s=(a<0.0)==(b<0.0)?1.0:-1.0;q-=s;r+=s*b;}return fabs(r)<fabs(b)?r:0.0;}
#undef V
#define V(k) double
#define A(k,i,x,y,j) NT(k,(double)(x)+(double)(y),X)
#define S(k,i,x,y,j) NT(k,(double)(x)-(double)(y),X)
#define M(k,i,x,y,j) NT(k,(double)(x)*(double)(y),X)
FI double DL(double a,double b,int*F){if(b==0.0){ER(1,F);return 0.0;}return trunc(a/b);}
#define D(k,i,x,y,j) NT(k,DL(x,y,F),X)
#define O(k,i,x,y,j) NT(k,DM(x,y,F),X)
#define Q(i,x,o,y,j) ((x)o(y))
#define TO(k,x,i) NT(k,x,X)
#define IN(x,i) ((long)(x))
FN double LR(int g,int4 l,long i,U){return TH(l,i,F)?as_double((long)CE(g,l.x+(int)i-1,X)):0.0;}
#define LO(k,l,x,i) LR(0,l,IN(x,i),X)
#define LC(k,l,x,i) LR(1,l,IN(x,i),X)
#define LB(k,l,x,i) NT(k,LR(l.w&1,l,IN(x,i),X),X)
#define PN(k,l) {(*(l)).y=0;(*(l)).w=16;}
FN void PB_(int4*l,double v,U){int n=(*l).y;if((*l).w&2){ER(1,F);return;}if(n==(*l).z&&!PR(l,n?2*n:2,n,1,X))return;HP((*l).x+n)=as_long(v);(*l).y=n+1;}
FN void PZ_(int4 l,long i,double v,U){if(TH(l,i,F))HP(l.x+(int)i-1)=as_long(v);}
FN void PG_(int4*l,long n,double v,U){if(n<1||n>0x3ffffff){ER(1,F);return;}if(!PR(l,(int)n,0,1,X))return;
 for(int k=0;k<(int)n;k++)HP((*l).x+k)=as_long(v);N[0]-=(int)n>>2;(*l).y=(int)n;(*l).w=18;}
FN void PC_(int4*l,int4 s,int k,U){int n=s.y;if(!PR(l,n,0,1,X))return;
 for(int j=0;j<n;j++)HP((*l).x+j)=as_long(NT(k,LR(s.w&1,s,j+1,X),X));N[0]-=n>>2;(*l).y=n;(*l).w=(s.w&2)|16;}
#define PB(k,l,x,i) PB_(l,NT(k,x,X),X);
#define PZ(k,l,n,j,x,i) PZ_(l,IN(n,j),NT(k,x,X),X);
#define PG(k,l,n,j,x,i) PG_(l,IN(n,j),NT(k,x,X),X);
#define PC(k,l,s) PC_(l,s,k,X);
#define PE(k,l,n,f) PE_(l,n,f,1,X);
#define GM(a,b,f,m,n) 0
#define QD(k,g,a,o,b) ;
#define LD(k,p) as_double(E(p))
#define ST(k,p,v) E(p)=as_long(v);
#define SA(k) {E(1)=0;}
#define PL(k,p) (p+1)
#endif
