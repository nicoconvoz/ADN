typedef ulong4 wide;
wide wl(long a){wide r=(wide)(0,0,0,0);r.s0=a;r.s1=r.s2=(ulong)(a>>63);return r;}
int ai(int a,int b,int*F){int r=(int)((uint)a+(uint)b);*F|=((a^r)&(b^r))<0;return r;}
int si(int a,int b,int*F){int r=(int)((uint)a-(uint)b);*F|=((a^b)&(a^r))<0;return r;}
int mi(int a,int b,int*F){int r=(int)((uint)a*(uint)b);*F|=mul_hi(a,b)!=(r>>31);return r;}
long al(long a,long b,int*F){long r=(long)((ulong)a+(ulong)b);*F|=((a^r)&(b^r))<0;return r;}
long sl(long a,long b,int*F){long r=(long)((ulong)a-(ulong)b);*F|=((a^b)&(a^r))<0;return r;}
long mil(int a,int b){return (long)a*(long)b;}
long ml(long a,long b,int*F){long r=(long)((ulong)a*(ulong)b);*F|=mul_hi(a,b)!=(r>>63);return r;}
int di(int a,int b,int*F){if(b==0){*F=1;return 0;}return a/b;}
int ri(int a,int b,int*F){if(b==0){*F=1;return 0;}return a%b;}
long dl(long a,long b,int*F){if(b==0){*F=1;return 0;}return a/b;}
long rl(long a,long b,int*F){if(b==0){*F=1;return 0;}return a%b;}
int li(long a,int*F){int r=(int)a;*F|=r!=a;return r;}
long wtl(wide a,int*F){ulong s=(ulong)((long)a.s0>>63);*F|=(a.s1!=s)|(a.s2!=s);return (long)a.s0;}
wide aw(wide a,wide b,int*F){wide r=(wide)(0,0,0,0);ulong c,t;r.s0=a.s0+b.s0;c=r.s0<a.s0;t=a.s1+c;c=t<c;r.s1=t+b.s1;c+=r.s1<t;r.s2=a.s2+b.s2+c;*F|=(long)((a.s2^r.s2)&(b.s2^r.s2))<0;return r;}
wide nw(wide a){wide r=(wide)(0,0,0,0);ulong c;r.s0=~a.s0+1;c=r.s0==0;r.s1=~a.s1+c;c=c&&r.s1==0;r.s2=~a.s2+c;return r;}
wide sw(wide a,wide b,int*F){return aw(a,nw(b),F);}
wide mll(long a,long b){wide r=(wide)(0,0,0,0);r.s0=(ulong)a*(ulong)b;r.s1=(ulong)mul_hi(a,b);r.s2=(ulong)((long)r.s1>>63);return r;}
int bw(wide a){return a.s2?192-(int)clz(a.s2):a.s1?128-(int)clz(a.s1):64-(int)clz(a.s0);}
wide mw(wide a,wide b,int*F){int s=((long)(a.s2^b.s2))<0;if((long)a.s2<0)a=nw(a);if((long)b.s2<0)b=nw(b);*F|=bw(a)+bw(b)>190;
 wide r=(wide)(0,0,0,0);ulong t,c;r.s0=a.s0*b.s0;r.s1=mul_hi(a.s0,b.s0);t=a.s0*b.s1;r.s1+=t;c=r.s1<t;t=a.s1*b.s0;r.s1+=t;c+=r.s1<t;
 r.s2=c+mul_hi(a.s0,b.s1)+mul_hi(a.s1,b.s0)+a.s1*b.s1+a.s0*b.s2+a.s2*b.s0;return s?nw(r):r;}
int gew(wide a,wide b){return a.s2!=b.s2?a.s2>b.s2:a.s1!=b.s1?a.s1>b.s1:a.s0>=b.s0;}
wide shw(wide a,int n){wide r=(wide)(0,0,0,0);while(n>=64){a.s2=a.s1;a.s1=a.s0;a.s0=0;n-=64;}if(n==0)return a;r.s2=(a.s2<<n)|(a.s1>>(64-n));r.s1=(a.s1<<n)|(a.s0>>(64-n));r.s0=a.s0<<n;return r;}
wide qw(wide a,wide b,int*F,int rest){int sa=(long)a.s2<0,sb=(long)b.s2<0,g=0;if(sa)a=nw(a);if(sb)b=nw(b);wide q=wl(0);int k=bw(a),j=bw(b);if(j==0){*F=1;return q;}k-=j;
 if(k>=0){b=shw(b,k);for(;k>=0;k--){if(gew(a,b)){a=aw(a,nw(b),&g);{ulong u=1UL<<(k&63);if(k<64)q.s0|=u;else if(k<128)q.s1|=u;else q.s2|=u;}}b.s0=(b.s0>>1)|(b.s1<<63);b.s1=(b.s1>>1)|(b.s2<<63);b.s2>>=1;}}
 if(rest)return sa?nw(a):a;return sa!=sb?nw(q):q;}
int cw(wide a,wide b){int g=0;wide d=aw(a,nw(b),&g);return (long)d.s2<0?-1:(d.s0|d.s1|d.s2)?1:0;}
