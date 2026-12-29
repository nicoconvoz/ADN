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
int f_raiz(int v_n,int*F){
 int v_r=0; int v_s=0;
 if((v_n<1)){
  return 0;
 }
 v_r=v_n;
 v_s=di(ai(v_n,1,F),2,F);
 while((v_s<v_r)&&!*F){
  v_r=v_s;
  v_s=di(ai(v_r,di(v_n,v_r,F),F),2,F);
 }
 return v_r;
}
int f_onda(int v_giro,int*F){
 int v_g=0; int v_q=0; int v_r=0;
 v_g=si(v_giro,mi(di(v_giro,6283186,F),6283186,F),F);
 if((v_g>3141593)){
  v_g=si(v_g,6283186,F);
 }
 if((v_g<(-3141593))){
  v_g=ai(v_g,6283186,F);
 }
 if((v_g>1570796)){
  v_g=si(3141593,v_g,F);
 }
 if((v_g<(-1570796))){
  v_g=si((-3141593),v_g,F);
 }
 v_q=li(dl(mil(v_g,v_g),(long)(1000000),F),F);
 v_r=si(1000000,di(v_q,72,F),F);
 v_r=si(1000000,li(dl(mil(v_q,v_r),(long)(42000000),F),F),F);
 v_r=si(1000000,li(dl(mil(v_q,v_r),(long)(20000000),F),F),F);
 v_r=si(1000000,li(dl(mil(v_q,v_r),(long)(6000000),F),F),F);
 return li(dl(mil(v_g,v_r),(long)(1000000),F),F);
}
int f_aprieta(int v_cuanto,int*F){
 int v_y=0;
 if((v_cuanto>=3000000)){
  return 1000000;
 }
 if((v_cuanto<=(-3000000))){
  return (-1000000);
 }
 v_y=di(v_cuanto,1000,F);
 return li(dl(ml(mil(v_y,ai(27000000,mi(v_y,v_y,F),F)),(long)(1000),F),(long)(ai(27000000,mi(mi(9,v_y,F),v_y,F),F)),F),F);
}
wide f_arranca(__global const int*v_rasgo,__global const int*v_oye,__global const int*v_moye,__global const int*v_codo,__global const int*v_nariz,__global const int*v_mcodo,__global const int*v_mlado,int v_lazos,int v_comienzo,int v_toque,int*F,__global int*EM,__global ulong*EV,int*FALTA){const int LL=get_local_id(0);const int n_rasgo=1899;const int n_oye=44310;const int n_moye=243;const int n_codo=211;const int n_nariz=211;const int n_mcodo=81;const int n_mlado=81;
 int v_cuantas=0; int v_fibras=0; int v_junto=0; int v_fila=0;int n_vida=0;int n_manda=0;int n_habla=0;int n_fijo=0;int n_freno=0;int n_tira=0;int n_dobla=0;int n_pide=0;int n_ang=0;int n_cose=0;int n_sene=0;int n_cenx=0;int n_ceny=0;int n_eraa=0;int n_erax=0;int n_eray=0; int v_ia=0; int v_k=0;int n_sirve=0;int n_fibra=0;int n_moyen=0;int n_mhasta=0; int v_van=0; int v_ja=0;int n_viva=0;int n_oyen=0;int n_ohasta=0;int n_grita=0; int v_hasta=0; int v_vivas=0; int v_firmes=0; int v_ca=0; int v_ma=0; int v_pasos=0; int v_final=0; int v_va=0; int v_meneo=0; int v_meneado=0; int v_vez=0; int v_musculo=0; int v_jx=0; int v_jy=0; int v_jr=0; int v_tocado=0; int v_lejosx=0; int v_lejosy=0; long v_rumbo=0;int n_vidab=0;int n_tirab=0;int n_doblab=0;int n_angb=0;int n_cenxb=0;int n_cenyb=0; int v_lejosxb=0; int v_lejosyb=0; int v_rumbob=0; int v_nx=0; int v_ny=0; int v_nr=0; int v_hx=0; int v_hy=0; int v_hr=0; long v_wx=0; int v_wy=0; int v_wc=0; int v_ws=0; int v_nadado=0; int v_suelto=0; int v_apurado=0; int v_ra=0; int v_q=0; long v_sale=0; int v_ad=0; int v_at=0; int v_u=0; int v_pa=0; int v_pb=0; int v_mb=0; int v_sa=0; int v_a11=0; int v_a12=0; long v_a13=0; int v_a22=0; long v_a23=0; wide v_a33; long v_b1=0; long v_b2=0; long v_b3=0; int v_fxx=0; int v_fxy=0; int v_fyy=0; int v_ua=0; int v_ub=0; long v_tx=0; long v_ty=0; long v_ea=0; long v_eb=0; wide v_m1; wide v_m2; wide v_m3; wide v_de; int v_uc=0; int v_hueco=0; int v_otravez=0;
 v_cuantas=n_codo;
 v_fibras=n_mcodo;
 v_junto=f_raiz(mi(v_lazos,1000000,F),F);
 v_fila=di(n_oye,v_cuantas,F);
 n_vida=0;
 n_manda=0;
 n_habla=0;
 n_fijo=0;
 n_freno=0;
 n_tira=0;
 n_dobla=23;if(n_dobla>23){*F=1;n_dobla=23;}for(int i=0;i<n_dobla;i++)EM[(1136+i)*64+LL]=0;
 n_pide=23;if(n_pide>23){*F=1;n_pide=23;}for(int i=0;i<n_pide;i++)EM[(1159+i)*64+LL]=0;
 n_ang=24;if(n_ang>24){*F=1;n_ang=24;}for(int i=0;i<n_ang;i++)EM[(1182+i)*64+LL]=0;
 n_cose=24;if(n_cose>24){*F=1;n_cose=24;}for(int i=0;i<n_cose;i++)EM[(1206+i)*64+LL]=0;
 n_sene=24;if(n_sene>24){*F=1;n_sene=24;}for(int i=0;i<n_sene;i++)EM[(1230+i)*64+LL]=0;
 n_cenx=0;
 n_ceny=24;if(n_ceny>24){*F=1;n_ceny=24;}for(int i=0;i<n_ceny;i++)EM[(1278+i)*64+LL]=0;
 n_eraa=24;if(n_eraa>24){*F=1;n_eraa=24;}for(int i=0;i<n_eraa;i++)EM[(1302+i)*64+LL]=0;
 n_erax=24;if(n_erax>24){*F=1;n_erax=24;}for(int i=0;i<n_erax;i++)EM[(1326+i)*64+LL]=0;
 n_eray=24;if(n_eray>24){*F=1;n_eray=24;}for(int i=0;i<n_eray;i++)EM[(1350+i)*64+LL]=0;
 v_ia=1;
 while((v_ia<=v_cuantas)&&!*F){
  if(n_vida<211)EM[(0+n_vida++)*64+LL]=mi(si(li(rl(al((long)(mi(si(v_ia,1,F),7919,F)),mil(v_comienzo,104729),F),(long)(2001),F),F),1000,F),100,F);else *F=1;
  if(n_manda<211)EM[(211+n_manda++)*64+LL]=0;else *F=1;
  if(n_habla<211)EM[(422+n_habla++)*64+LL]=0;else *F=1;
  if(n_fijo<211)EM[(633+n_fijo++)*64+LL]=mi(v_rasgo[si(mi(v_ia,9,F),4,F)-1],1000000,F);else *F=1;
  v_k=v_rasgo[si(mi(v_ia,9,F),1,F)-1];
  if((v_k<0)){
   v_k=(-v_k);
  }
  if(n_freno<211)EM[(844+n_freno++)*64+LL]=mi(5,ai(40,v_k,F),F);else *F=1;
  v_ia=ai(v_ia,1,F);
 }
 n_sirve=v_cuantas;if(n_sirve>211){*F=1;n_sirve=211;}for(int i=0;i<n_sirve;i++)EM[(1374+i)*64+LL]=0;
 n_fibra=0;
 n_moyen=0;
 n_mhasta=0;
 v_ia=1;
 while((v_ia<=v_cuantas)&&!*F){
  if((v_rasgo[si(mi(v_ia,9,F),8,F)-1]!=0)){
   EM[(1374+v_ia-1)*64+LL]=1;
  }
  v_ia=ai(v_ia,1,F);
 }
 v_ia=1;
 while((v_ia<=v_fibras)&&!*F){
  if(n_tira<81)EM[(1055+n_tira++)*64+LL]=0;else *F=1;
  v_van=n_moyen;
  v_k=si(mi(v_ia,3,F),2,F);
  while((v_k<=mi(v_ia,3,F))&&!*F){
   v_ja=v_moye[v_k-1];
   if((v_rasgo[si(mi(v_ja,9,F),2,F)-1]!=0)){
    if(n_moyen<243)EM[(1666+n_moyen++)*64+LL]=v_ja;else *F=1;
    EM[(1374+v_ja-1)*64+LL]=1;
   }
   v_k=ai(v_k,1,F);
  }
  if((n_moyen>v_van)){
   if(n_fibra<81)EM[(1585+n_fibra++)*64+LL]=v_ia;else *F=1;
   if(n_mhasta<81)EM[(1909+n_mhasta++)*64+LL]=n_moyen;else *F=1;
  }
  v_ia=ai(v_ia,1,F);
 }
 n_viva=0;
 n_oyen=0;
 n_ohasta=0;
 n_grita=v_cuantas;if(n_grita>211){*F=1;n_grita=211;}for(int i=0;i<n_grita;i++)EM[(3467+i)*64+LL]=0;
 v_ia=1;
 while((v_ia<=v_cuantas)&&!*F){
  if((EM[(1374+v_ia-1)*64+LL]==1)){
   if(n_viva<211)EM[(1990+n_viva++)*64+LL]=v_ia;else *F=1;
   v_k=ai(mi(si(v_ia,1,F),v_fila,F),1,F);
   v_hasta=ai(v_k,v_lazos,F);
   while((v_k<v_hasta)&&!*F){
    v_ja=v_oye[v_k-1];
    if(((v_ja>0)&&(v_rasgo[si(mi(v_ja,9,F),8,F)-1]!=0))){
     if(n_oyen<1055)EM[(2201+n_oyen++)*64+LL]=v_ja;else *F=1;
    }
    v_k=ai(v_k,1,F);
   }
   if(n_ohasta<211)EM[(3256+n_ohasta++)*64+LL]=n_oyen;else *F=1;
  }
  v_ia=ai(v_ia,1,F);
 }
 v_vivas=n_viva;
 v_firmes=n_fibra;
 if((v_firmes==0)){
  return wl(ml((long)(ai(mi(ai(mi(5000000,10000000,F),5000000,F),10000000,F),5000000,F)),1000000000000L,F));
 }
 v_ca=f_onda(1570796,F);
 v_ma=0;
 v_k=1;
 while((v_k<=24)&&!*F){
  if(n_cenx<24)EM[(1254+n_cenx++)*64+LL]=di(mi(si(mi(2,v_k,F),1,F),v_ca,F),48,F);else *F=1;
  v_ma=ai(v_ma,EM[(1254+v_k-1)*64+LL],F);
  v_k=ai(v_k,1,F);
 }
 v_k=1;
 while((v_k<=24)&&!*F){
  EM[(1254+v_k-1)*64+LL]=si(EM[(1254+v_k-1)*64+LL],di(v_ma,24,F),F);
  v_k=ai(v_k,1,F);
 }
 v_pasos=0;
 v_final=500;
 v_va=1;
 while((v_va<=v_vivas)&&!*F){
  v_ia=EM[(1990+v_va-1)*64+LL];
  if((v_toque<500)){
   v_final=525;
  }
  v_va=ai(v_va,1,F);
 }
 v_meneo=0;
 v_meneado=0;
 v_vez=0;
 v_musculo=0;
 v_jx=0;
 v_jy=0;
 v_jr=0;
 v_tocado=0;
 v_lejosx=0;
 v_lejosy=0;
 v_rumbo=(long)(0);
 for(int i=0;i<n_vida;i++)EM[(3678+i)*64+LL]=EM[(0+i)*64+LL];n_vidab=n_vida;
 for(int i=0;i<n_tira;i++)EM[(3889+i)*64+LL]=EM[(1055+i)*64+LL];n_tirab=n_tira;
 for(int i=0;i<n_dobla;i++)EM[(3970+i)*64+LL]=EM[(1136+i)*64+LL];n_doblab=n_dobla;
 for(int i=0;i<n_ang;i++)EM[(3993+i)*64+LL]=EM[(1182+i)*64+LL];n_angb=n_ang;
 for(int i=0;i<n_cenx;i++)EM[(4017+i)*64+LL]=EM[(1254+i)*64+LL];n_cenxb=n_cenx;
 for(int i=0;i<n_ceny;i++)EM[(4041+i)*64+LL]=EM[(1278+i)*64+LL];n_cenyb=n_ceny;
 v_lejosxb=0;
 v_lejosyb=0;
 v_rumbob=0;
 v_nx=0;
 v_ny=0;
 v_nr=0;
 v_hx=0;
 v_hy=0;
 v_hr=0;
 v_wx=(long)(0);
 v_wy=0;
 v_wc=0;
 v_ws=0;
 v_nadado=0;
 v_suelto=0;
 v_apurado=0;
 EV[(0)*64+LL]=(ulong)(long)v_cuantas;EV[(1)*64+LL]=(ulong)(long)v_fibras;EV[(2)*64+LL]=(ulong)(long)v_junto;EV[(3)*64+LL]=(ulong)(long)v_fila;EV[(4)*64+LL]=(ulong)(long)n_vida;EV[(5)*64+LL]=(ulong)(long)n_manda;EV[(6)*64+LL]=(ulong)(long)n_habla;EV[(7)*64+LL]=(ulong)(long)n_fijo;EV[(8)*64+LL]=(ulong)(long)n_freno;EV[(9)*64+LL]=(ulong)(long)n_tira;EV[(10)*64+LL]=(ulong)(long)n_dobla;EV[(11)*64+LL]=(ulong)(long)n_pide;EV[(12)*64+LL]=(ulong)(long)n_ang;EV[(13)*64+LL]=(ulong)(long)n_cose;EV[(14)*64+LL]=(ulong)(long)n_sene;EV[(15)*64+LL]=(ulong)(long)n_cenx;EV[(16)*64+LL]=(ulong)(long)n_ceny;EV[(17)*64+LL]=(ulong)(long)n_eraa;EV[(18)*64+LL]=(ulong)(long)n_erax;EV[(19)*64+LL]=(ulong)(long)n_eray;EV[(20)*64+LL]=(ulong)(long)v_ia;EV[(21)*64+LL]=(ulong)(long)v_k;EV[(22)*64+LL]=(ulong)(long)n_sirve;EV[(23)*64+LL]=(ulong)(long)n_fibra;EV[(24)*64+LL]=(ulong)(long)n_moyen;EV[(25)*64+LL]=(ulong)(long)n_mhasta;EV[(26)*64+LL]=(ulong)(long)v_van;EV[(27)*64+LL]=(ulong)(long)v_ja;EV[(28)*64+LL]=(ulong)(long)n_viva;EV[(29)*64+LL]=(ulong)(long)n_oyen;EV[(30)*64+LL]=(ulong)(long)n_ohasta;EV[(31)*64+LL]=(ulong)(long)n_grita;EV[(32)*64+LL]=(ulong)(long)v_hasta;EV[(33)*64+LL]=(ulong)(long)v_vivas;EV[(34)*64+LL]=(ulong)(long)v_firmes;EV[(35)*64+LL]=(ulong)(long)v_ca;EV[(36)*64+LL]=(ulong)(long)v_ma;EV[(37)*64+LL]=(ulong)(long)v_pasos;EV[(38)*64+LL]=(ulong)(long)v_final;EV[(39)*64+LL]=(ulong)(long)v_va;EV[(40)*64+LL]=(ulong)(long)v_meneo;EV[(41)*64+LL]=(ulong)(long)v_meneado;EV[(42)*64+LL]=(ulong)(long)v_vez;EV[(43)*64+LL]=(ulong)(long)v_musculo;EV[(44)*64+LL]=(ulong)(long)v_jx;EV[(45)*64+LL]=(ulong)(long)v_jy;EV[(46)*64+LL]=(ulong)(long)v_jr;EV[(47)*64+LL]=(ulong)(long)v_tocado;EV[(48)*64+LL]=(ulong)(long)v_lejosx;EV[(49)*64+LL]=(ulong)(long)v_lejosy;EV[(50)*64+LL]=(ulong)(long)v_rumbo;EV[(51)*64+LL]=(ulong)(long)n_vidab;EV[(52)*64+LL]=(ulong)(long)n_tirab;EV[(53)*64+LL]=(ulong)(long)n_doblab;EV[(54)*64+LL]=(ulong)(long)n_angb;EV[(55)*64+LL]=(ulong)(long)n_cenxb;EV[(56)*64+LL]=(ulong)(long)n_cenyb;EV[(57)*64+LL]=(ulong)(long)v_lejosxb;EV[(58)*64+LL]=(ulong)(long)v_lejosyb;EV[(59)*64+LL]=(ulong)(long)v_rumbob;EV[(60)*64+LL]=(ulong)(long)v_nx;EV[(61)*64+LL]=(ulong)(long)v_ny;EV[(62)*64+LL]=(ulong)(long)v_nr;EV[(63)*64+LL]=(ulong)(long)v_hx;EV[(64)*64+LL]=(ulong)(long)v_hy;EV[(65)*64+LL]=(ulong)(long)v_hr;EV[(66)*64+LL]=(ulong)(long)v_wx;EV[(67)*64+LL]=(ulong)(long)v_wy;EV[(68)*64+LL]=(ulong)(long)v_wc;EV[(69)*64+LL]=(ulong)(long)v_ws;EV[(70)*64+LL]=(ulong)(long)v_nadado;EV[(71)*64+LL]=(ulong)(long)v_suelto;EV[(72)*64+LL]=(ulong)(long)v_apurado;EV[(73)*64+LL]=(ulong)(long)v_ra;EV[(74)*64+LL]=(ulong)(long)v_q;EV[(75)*64+LL]=(ulong)(long)v_sale;EV[(76)*64+LL]=(ulong)(long)v_ad;EV[(77)*64+LL]=(ulong)(long)v_at;EV[(78)*64+LL]=(ulong)(long)v_u;EV[(79)*64+LL]=(ulong)(long)v_pa;EV[(80)*64+LL]=(ulong)(long)v_pb;EV[(81)*64+LL]=(ulong)(long)v_mb;EV[(82)*64+LL]=(ulong)(long)v_sa;EV[(83)*64+LL]=(ulong)(long)v_a11;EV[(84)*64+LL]=(ulong)(long)v_a12;EV[(85)*64+LL]=(ulong)(long)v_a13;EV[(86)*64+LL]=(ulong)(long)v_a22;EV[(87)*64+LL]=(ulong)(long)v_a23;EV[(88)*64+LL]=v_a33.s0;EV[(89)*64+LL]=v_a33.s1;EV[(90)*64+LL]=v_a33.s2;EV[(91)*64+LL]=(ulong)(long)v_b1;EV[(92)*64+LL]=(ulong)(long)v_b2;EV[(93)*64+LL]=(ulong)(long)v_b3;EV[(94)*64+LL]=(ulong)(long)v_fxx;EV[(95)*64+LL]=(ulong)(long)v_fxy;EV[(96)*64+LL]=(ulong)(long)v_fyy;EV[(97)*64+LL]=(ulong)(long)v_ua;EV[(98)*64+LL]=(ulong)(long)v_ub;EV[(99)*64+LL]=(ulong)(long)v_tx;EV[(100)*64+LL]=(ulong)(long)v_ty;EV[(101)*64+LL]=(ulong)(long)v_ea;EV[(102)*64+LL]=(ulong)(long)v_eb;EV[(103)*64+LL]=v_m1.s0;EV[(104)*64+LL]=v_m1.s1;EV[(105)*64+LL]=v_m1.s2;EV[(106)*64+LL]=v_m2.s0;EV[(107)*64+LL]=v_m2.s1;EV[(108)*64+LL]=v_m2.s2;EV[(109)*64+LL]=v_m3.s0;EV[(110)*64+LL]=v_m3.s1;EV[(111)*64+LL]=v_m3.s2;EV[(112)*64+LL]=v_de.s0;EV[(113)*64+LL]=v_de.s1;EV[(114)*64+LL]=v_de.s2;EV[(115)*64+LL]=(ulong)(long)v_uc;EV[(116)*64+LL]=(ulong)(long)v_hueco;EV[(117)*64+LL]=(ulong)(long)v_otravez;*FALTA=1;return wl(0);
}
wide f_nado(__global const int*v_rasgo,__global const int*v_oye,__global const int*v_moye,__global const int*v_codo,__global const int*v_nariz,__global const int*v_mcodo,__global const int*v_mlado,int v_lazos,int v_comienzo,int v_toque,int*F,__global int*EM,__global ulong*EV,int*FALTA){const int LL=get_local_id(0);const int n_rasgo=1899;const int n_oye=44310;const int n_moye=243;const int n_codo=211;const int n_nariz=211;const int n_mcodo=81;const int n_mlado=81;
 int v_cuantas=0; int v_fibras=0; int v_junto=0; int v_fila=0;int n_vida=0;int n_manda=0;int n_habla=0;int n_fijo=0;int n_freno=0;int n_tira=0;int n_dobla=0;int n_pide=0;int n_ang=0;int n_cose=0;int n_sene=0;int n_cenx=0;int n_ceny=0;int n_eraa=0;int n_erax=0;int n_eray=0; int v_ia=0; int v_k=0;int n_sirve=0;int n_fibra=0;int n_moyen=0;int n_mhasta=0; int v_van=0; int v_ja=0;int n_viva=0;int n_oyen=0;int n_ohasta=0;int n_grita=0; int v_hasta=0; int v_vivas=0; int v_firmes=0; int v_ca=0; int v_ma=0; int v_pasos=0; int v_final=0; int v_va=0; int v_meneo=0; int v_meneado=0; int v_vez=0; int v_musculo=0; int v_jx=0; int v_jy=0; int v_jr=0; int v_tocado=0; int v_lejosx=0; int v_lejosy=0; long v_rumbo=0;int n_vidab=0;int n_tirab=0;int n_doblab=0;int n_angb=0;int n_cenxb=0;int n_cenyb=0; int v_lejosxb=0; int v_lejosyb=0; int v_rumbob=0; int v_nx=0; int v_ny=0; int v_nr=0; int v_hx=0; int v_hy=0; int v_hr=0; long v_wx=0; int v_wy=0; int v_wc=0; int v_ws=0; int v_nadado=0; int v_suelto=0; int v_apurado=0; int v_ra=0; int v_q=0; long v_sale=0; int v_ad=0; int v_at=0; int v_u=0; int v_pa=0; int v_pb=0; int v_mb=0; int v_sa=0; int v_a11=0; int v_a12=0; long v_a13=0; int v_a22=0; long v_a23=0; wide v_a33; long v_b1=0; long v_b2=0; long v_b3=0; int v_fxx=0; int v_fxy=0; int v_fyy=0; int v_ua=0; int v_ub=0; long v_tx=0; long v_ty=0; long v_ea=0; long v_eb=0; wide v_m1; wide v_m2; wide v_m3; wide v_de; int v_uc=0; int v_hueco=0; int v_otravez=0;
 v_cuantas=(int)EV[(0)*64+LL];v_fibras=(int)EV[(1)*64+LL];v_junto=(int)EV[(2)*64+LL];v_fila=(int)EV[(3)*64+LL];n_vida=(int)EV[(4)*64+LL];n_manda=(int)EV[(5)*64+LL];n_habla=(int)EV[(6)*64+LL];n_fijo=(int)EV[(7)*64+LL];n_freno=(int)EV[(8)*64+LL];n_tira=(int)EV[(9)*64+LL];n_dobla=(int)EV[(10)*64+LL];n_pide=(int)EV[(11)*64+LL];n_ang=(int)EV[(12)*64+LL];n_cose=(int)EV[(13)*64+LL];n_sene=(int)EV[(14)*64+LL];n_cenx=(int)EV[(15)*64+LL];n_ceny=(int)EV[(16)*64+LL];n_eraa=(int)EV[(17)*64+LL];n_erax=(int)EV[(18)*64+LL];n_eray=(int)EV[(19)*64+LL];v_ia=(int)EV[(20)*64+LL];v_k=(int)EV[(21)*64+LL];n_sirve=(int)EV[(22)*64+LL];n_fibra=(int)EV[(23)*64+LL];n_moyen=(int)EV[(24)*64+LL];n_mhasta=(int)EV[(25)*64+LL];v_van=(int)EV[(26)*64+LL];v_ja=(int)EV[(27)*64+LL];n_viva=(int)EV[(28)*64+LL];n_oyen=(int)EV[(29)*64+LL];n_ohasta=(int)EV[(30)*64+LL];n_grita=(int)EV[(31)*64+LL];v_hasta=(int)EV[(32)*64+LL];v_vivas=(int)EV[(33)*64+LL];v_firmes=(int)EV[(34)*64+LL];v_ca=(int)EV[(35)*64+LL];v_ma=(int)EV[(36)*64+LL];v_pasos=(int)EV[(37)*64+LL];v_final=(int)EV[(38)*64+LL];v_va=(int)EV[(39)*64+LL];v_meneo=(int)EV[(40)*64+LL];v_meneado=(int)EV[(41)*64+LL];v_vez=(int)EV[(42)*64+LL];v_musculo=(int)EV[(43)*64+LL];v_jx=(int)EV[(44)*64+LL];v_jy=(int)EV[(45)*64+LL];v_jr=(int)EV[(46)*64+LL];v_tocado=(int)EV[(47)*64+LL];v_lejosx=(int)EV[(48)*64+LL];v_lejosy=(int)EV[(49)*64+LL];v_rumbo=(long)EV[(50)*64+LL];n_vidab=(int)EV[(51)*64+LL];n_tirab=(int)EV[(52)*64+LL];n_doblab=(int)EV[(53)*64+LL];n_angb=(int)EV[(54)*64+LL];n_cenxb=(int)EV[(55)*64+LL];n_cenyb=(int)EV[(56)*64+LL];v_lejosxb=(int)EV[(57)*64+LL];v_lejosyb=(int)EV[(58)*64+LL];v_rumbob=(int)EV[(59)*64+LL];v_nx=(int)EV[(60)*64+LL];v_ny=(int)EV[(61)*64+LL];v_nr=(int)EV[(62)*64+LL];v_hx=(int)EV[(63)*64+LL];v_hy=(int)EV[(64)*64+LL];v_hr=(int)EV[(65)*64+LL];v_wx=(long)EV[(66)*64+LL];v_wy=(int)EV[(67)*64+LL];v_wc=(int)EV[(68)*64+LL];v_ws=(int)EV[(69)*64+LL];v_nadado=(int)EV[(70)*64+LL];v_suelto=(int)EV[(71)*64+LL];v_apurado=(int)EV[(72)*64+LL];v_ra=(int)EV[(73)*64+LL];v_q=(int)EV[(74)*64+LL];v_sale=(long)EV[(75)*64+LL];v_ad=(int)EV[(76)*64+LL];v_at=(int)EV[(77)*64+LL];v_u=(int)EV[(78)*64+LL];v_pa=(int)EV[(79)*64+LL];v_pb=(int)EV[(80)*64+LL];v_mb=(int)EV[(81)*64+LL];v_sa=(int)EV[(82)*64+LL];v_a11=(int)EV[(83)*64+LL];v_a12=(int)EV[(84)*64+LL];v_a13=(long)EV[(85)*64+LL];v_a22=(int)EV[(86)*64+LL];v_a23=(long)EV[(87)*64+LL];v_a33.s0=EV[(88)*64+LL];v_a33.s1=EV[(89)*64+LL];v_a33.s2=EV[(90)*64+LL];v_b1=(long)EV[(91)*64+LL];v_b2=(long)EV[(92)*64+LL];v_b3=(long)EV[(93)*64+LL];v_fxx=(int)EV[(94)*64+LL];v_fxy=(int)EV[(95)*64+LL];v_fyy=(int)EV[(96)*64+LL];v_ua=(int)EV[(97)*64+LL];v_ub=(int)EV[(98)*64+LL];v_tx=(long)EV[(99)*64+LL];v_ty=(long)EV[(100)*64+LL];v_ea=(long)EV[(101)*64+LL];v_eb=(long)EV[(102)*64+LL];v_m1.s0=EV[(103)*64+LL];v_m1.s1=EV[(104)*64+LL];v_m1.s2=EV[(105)*64+LL];v_m2.s0=EV[(106)*64+LL];v_m2.s1=EV[(107)*64+LL];v_m2.s2=EV[(108)*64+LL];v_m3.s0=EV[(109)*64+LL];v_m3.s1=EV[(110)*64+LL];v_m3.s2=EV[(111)*64+LL];v_de.s0=EV[(112)*64+LL];v_de.s1=EV[(113)*64+LL];v_de.s2=EV[(114)*64+LL];v_uc=(int)EV[(115)*64+LL];v_hueco=(int)EV[(116)*64+LL];v_otravez=(int)EV[(117)*64+LL];
 int turno=0;while((v_pasos<v_final)&&!*F&&turno<50){turno++;
  v_va=1;
  while((v_va<=v_vivas)&&!*F){
   v_ia=EM[(1990+v_va-1)*64+LL];
   v_ra=mi(v_ia,9,F);
   v_q=f_aprieta(EM[(0+v_ia-1)*64+LL],F);
   EM[(211+v_ia-1)*64+LL]=v_q;
   EM[(422+v_ia-1)*64+LL]=mi(v_rasgo[si(v_ra,8,F)-1],v_q,F);
   EM[(3467+v_ia-1)*64+LL]=mi(v_rasgo[si(v_ra,2,F)-1],v_q,F);
   v_va=ai(v_va,1,F);
  }
  v_va=1;
  v_k=1;
  while((v_va<=v_vivas)&&!*F){
   v_ia=EM[(1990+v_va-1)*64+LL];
   v_ra=mi(si(v_ia,1,F),9,F);
   v_ca=v_codo[v_ia-1];
   v_sale=(long)(0);
   v_hasta=EM[(3256+v_va-1)*64+LL];
   while((v_k<=v_hasta)&&!*F){
    v_sale=(long)(li(al(v_sale,(long)(EM[(422+EM[(2201+v_k-1)*64+LL]-1)*64+LL]),F),F));
    v_k=ai(v_k,1,F);
   }
   v_ad=si(v_ca,4,F);
   if((v_ad<1)){
    v_ad=1;
   }
   v_at=ai(v_ca,4,F);
   if((v_at>23)){
    v_at=23;
   }
   v_sale=al((long)(ai(ai(li(dl(ml(v_sale,(long)(1000),F),(long)(v_junto),F),F),EM[(633+v_ia-1)*64+LL],F),mi(v_rasgo[ai(v_ra,9,F)-1],EM[(211+v_ia-1)*64+LL],F),F)),mil(3,ai(ai(mi(v_rasgo[ai(v_ra,2,F)-1],EM[(1136+v_ca-1)*64+LL],F),mi(v_rasgo[ai(v_ra,3,F)-1],EM[(1136+v_ad-1)*64+LL],F),F),mi(v_rasgo[ai(v_ra,4,F)-1],EM[(1136+v_at-1)*64+LL],F),F)),F);
   if(((v_tocado&&(v_pasos<ai(v_toque,25,F)))&&(v_nariz[v_ia-1]==1))){
    v_sale=al(v_sale,mil(v_rasgo[ai(v_ra,6,F)-1],4000000),F);
   }
   EM[(0+v_ia-1)*64+LL]=ai(EM[(0+v_ia-1)*64+LL],li(dl(mil(si(li(dl(v_sale,(long)(40),F),F),EM[(0+v_ia-1)*64+LL],F),40),(long)(EM[(844+v_ia-1)*64+LL]),F),F),F);
   v_va=ai(v_va,1,F);
  }
  v_k=1;
  while((v_k<=23)&&!*F){
   EM[(1159+v_k-1)*64+LL]=0;
   v_k=ai(v_k,1,F);
  }
  v_va=1;
  v_ja=1;
  while((v_va<=v_firmes)&&!*F){
   v_ia=EM[(1585+v_va-1)*64+LL];
   v_sale=(long)(0);
   v_hasta=EM[(1909+v_va-1)*64+LL];
   while((v_ja<=v_hasta)&&!*F){
    v_sale=(long)(li(al(v_sale,(long)(EM[(3467+EM[(1666+v_ja-1)*64+LL]-1)*64+LL]),F),F));
    v_ja=ai(v_ja,1,F);
   }
   v_sale=(long)(f_aprieta(li(dl(v_sale,(long)(40),F),F),F));
   if((v_sale<(long)(0))){
    v_sale=(long)(0);
   }
   v_sale=(long)(ai(EM[(1055+v_ia-1)*64+LL],di(li(sl(v_sale,(long)(EM[(1055+v_ia-1)*64+LL]),F),F),5,F),F));
   EM[(1055+v_ia-1)*64+LL]=li(v_sale,F);
   v_k=v_mcodo[v_ia-1];
   EM[(1159+v_k-1)*64+LL]=li(al((long)(EM[(1159+v_k-1)*64+LL]),ml((long)(v_mlado[v_ia-1]),v_sale,F),F),F);
   v_va=ai(v_va,1,F);
  }
  v_k=1;
  while((v_k<=23)&&!*F){
   v_ad=si(v_k,1,F);
   if((v_ad<1)){
    v_ad=1;
   }
   v_at=ai(v_k,1,F);
   if((v_at>23)){
    v_at=23;
   }
   v_q=EM[(1136+v_k-1)*64+LL];
   v_u=EM[(1159+v_k-1)*64+LL];
   if((v_u>2000000)){
    v_u=2000000;
   }
   if((v_u<(-2000000))){
    v_u=(-2000000);
   }
   v_u=ai(v_q,di(mi(ai(si(di(mi(v_u,18,F),100,F),v_q,F),si(di(ai(EM[(1136+v_ad-1)*64+LL],EM[(1136+v_at-1)*64+LL],F),2,F),v_q,F),F),2,F),15,F),F);
   if((v_u>350000)){
    v_u=350000;
   }
   if((v_u<(-350000))){
    v_u=(-350000);
   }
   if((v_u>v_q)){
    v_meneo=si(ai(v_meneo,v_u,F),v_q,F);
   }else{
    v_meneo=si(ai(v_meneo,v_q,F),v_u,F);
   }
   EM[(1136+v_k-1)*64+LL]=v_u;
   v_k=ai(v_k,1,F);
  }
  v_k=1;
  while((v_k<=24)&&!*F){
   EM[(1302+v_k-1)*64+LL]=EM[(1182+v_k-1)*64+LL];
   EM[(1326+v_k-1)*64+LL]=EM[(1254+v_k-1)*64+LL];
   EM[(1350+v_k-1)*64+LL]=EM[(1278+v_k-1)*64+LL];
   v_k=ai(v_k,1,F);
  }
  v_q=0;
  v_u=0;
  EM[(1182+1-1)*64+LL]=0;
  v_k=2;
  while((v_k<=24)&&!*F){
   v_q=ai(v_q,EM[(1136+si(v_k,1,F)-1)*64+LL],F);
   EM[(1182+v_k-1)*64+LL]=v_q;
   v_u=ai(v_u,v_q,F);
   v_k=ai(v_k,1,F);
  }
  v_u=di(v_u,24,F);
  v_pa=0;
  v_pb=0;
  v_ma=0;
  v_mb=0;
  v_k=1;
  while((v_k<=24)&&!*F){
   v_q=si(EM[(1182+v_k-1)*64+LL],v_u,F);
   EM[(1182+v_k-1)*64+LL]=v_q;
   v_ca=f_onda(ai(v_q,1570796,F),F);
   v_sa=f_onda(v_q,F);
   EM[(1206+v_k-1)*64+LL]=v_ca;
   EM[(1230+v_k-1)*64+LL]=v_sa;
   EM[(1254+v_k-1)*64+LL]=di(ai(mi(2,v_pa,F),v_ca,F),48,F);
   EM[(1278+v_k-1)*64+LL]=di(ai(mi(2,v_pb,F),v_sa,F),48,F);
   v_ma=ai(v_ma,EM[(1254+v_k-1)*64+LL],F);
   v_mb=ai(v_mb,EM[(1278+v_k-1)*64+LL],F);
   v_pa=ai(v_pa,v_ca,F);
   v_pb=ai(v_pb,v_sa,F);
   v_k=ai(v_k,1,F);
  }
  v_a11=0;
  v_a12=0;
  v_a13=(long)(0);
  v_a22=0;
  v_a23=(long)(0);
  v_a33=wl(0);
  v_b1=(long)(0);
  v_b2=(long)(0);
  v_b3=(long)(0);
  v_k=1;
  while((v_k<=24)&&!*F){
   EM[(1254+v_k-1)*64+LL]=si(EM[(1254+v_k-1)*64+LL],di(v_ma,24,F),F);
   EM[(1278+v_k-1)*64+LL]=si(EM[(1278+v_k-1)*64+LL],di(v_mb,24,F),F);
   v_ca=EM[(1206+v_k-1)*64+LL];
   v_sa=EM[(1230+v_k-1)*64+LL];
   v_fxx=si(14000000,li(dl(mil(mi(4,v_ca,F),v_ca),(long)(1000000),F),F),F);
   v_fxy=(-li(dl(mil(mi(4,v_ca,F),v_sa),(long)(1000000),F),F));
   v_fyy=si(14000000,li(dl(mil(mi(4,v_sa,F),v_sa),(long)(1000000),F),F),F);
   v_pa=EM[(1254+v_k-1)*64+LL];
   v_pb=EM[(1278+v_k-1)*64+LL];
   v_ua=si(v_pa,EM[(1326+v_k-1)*64+LL],F);
   v_ub=si(v_pb,EM[(1350+v_k-1)*64+LL],F);
   v_tx=sl(mil(v_fxy,v_pa),mil(v_fxx,v_pb),F);
   v_ty=sl(mil(v_fyy,v_pa),mil(v_fxy,v_pb),F);
   v_ea=al(mil(v_fxx,v_ua),mil(v_fxy,v_ub),F);
   v_eb=al(mil(v_fxy,v_ua),mil(v_fyy,v_ub),F);
   v_a11=ai(v_a11,v_fxx,F);
   v_a12=ai(v_a12,v_fxy,F);
   v_a22=ai(v_a22,v_fyy,F);
   v_a13=al(v_a13,v_tx,F);
   v_a23=al(v_a23,v_ty,F);
   v_a33=aw(sw(aw(v_a33,mll(v_ty,v_pa),F),wl(ml(v_tx,(long)(v_pb),F)),F),wl(2025462950000000L),F);
   v_b1=sl(v_b1,v_ea,F);
   v_b2=sl(v_b2,v_eb,F);
   v_b3=sl(v_b3,al(sl(ml(v_eb,(long)(v_pa),F),ml(v_ea,(long)(v_pb),F),F),ml(2025462950L,(long)(si(EM[(1182+v_k-1)*64+LL],EM[(1302+v_k-1)*64+LL],F)),F),F),F);
   v_k=ai(v_k,1,F);
  }
  v_m1=sw(mw(wl(v_a22),v_a33,F),mll(v_a23,v_a23),F);
  v_m2=sw(mw(wl(v_a12),v_a33,F),mll(v_a23,v_a13),F);
  v_m3=sw(mll(v_a12,v_a23),mll(v_a22,v_a13),F);
  v_de=aw(sw(mw(wl(v_a11),v_m1,F),mw(wl(v_a12),v_m2,F),F),mw(wl(v_a13),v_m3,F),F);
  v_ua=li(wtl(qw(mw(wl(1000),aw(sw(mw(wl(v_b1),v_m1,F),mw(wl(v_a12),sw(mw(wl(v_b2),v_a33,F),mll(v_a23,v_b3),F),F),F),mw(wl(v_a13),sw(mll(v_b2,v_a23),mll(v_a22,v_b3),F),F),F),F),v_de,F,0),F),F);
  v_ub=li(wtl(qw(mw(wl(1000),aw(sw(mw(wl(v_a11),sw(mw(wl(v_b2),v_a33,F),mll(v_b3,v_a23),F),F),mw(wl(v_b1),v_m2,F),F),mw(wl(v_a13),sw(mll(v_a12,v_b3),mll(v_b2,v_a13),F),F),F),F),v_de,F,0),F),F);
  v_uc=li(wtl(qw(mw(wl(1000000000L),aw(sw(mw(wl(v_a11),sw(mll(v_a22,v_b3),mll(v_a23,v_b2),F),F),mw(wl(v_a12),sw(mll(v_a12,v_b3),mll(v_b2,v_a13),F),F),F),mw(wl(v_b1),v_m3,F),F),F),v_de,F,0),F),F);
  v_ca=f_onda(ai(li(dl(v_rumbo,(long)(1000),F),F),1570796,F),F);
  v_sa=f_onda(li(dl(v_rumbo,(long)(1000),F),F),F);
  if((v_vez==2)){
   v_pa=EM[(1254+1-1)*64+LL];
   v_pb=EM[(1278+1-1)*64+LL];
   v_q=f_onda(ai(di(li(al(v_rumbo,(long)(v_uc),F),F),1000,F),1570796,F),F);
   v_u=f_onda(di(li(al(v_rumbo,(long)(v_uc),F),F),1000,F),F);
   v_tx=al((long)(ai(v_lejosx,li(dl(sl(mil(v_ca,v_ua),mil(v_sa,v_ub),F),(long)(1000000),F),F),F)),(long)(li(dl(sl(mil(v_q,v_pa),mil(v_u,v_pb),F),(long)(1000),F),F)),F);
   v_ty=(long)(ai(ai(v_lejosy,li(dl(al(mil(v_sa,v_ua),mil(v_ca,v_ub),F),(long)(1000000),F),F),F),li(dl(al(mil(v_u,v_pa),mil(v_q,v_pb),F),(long)(1000),F),F),F));
   v_hueco=li(dl(al(mil(li(sl(v_tx,v_wx,F),F),v_wc),mil(li(sl(v_ty,(long)(v_wy),F),F),v_ws),F),(long)(1000000),F),F);
   if((v_hueco<0)){
    v_ea=(long)(li(dl(al(mil(v_wc,v_ca),mil(v_ws,v_sa),F),(long)(1000000),F),F));
    v_eb=(long)(li(dl(sl(mil(v_ws,v_ca),mil(v_wc,v_sa),F),(long)(1000000),F),F));
    v_b1=ml(v_ea,(long)(1000000),F);
    v_b2=ml(v_eb,(long)(1000000),F);
    v_b3=sl(ml((long)(v_pa),v_b2,F),ml((long)(v_pb),v_b1,F),F);
    v_tx=(long)(li(wtl(qw(mw(wl(1000),aw(sw(mw(wl(v_b1),v_m1,F),mw(wl(v_a12),sw(mw(wl(v_b2),v_a33,F),mll(v_a23,v_b3),F),F),F),mw(wl(v_a13),sw(mll(v_b2,v_a23),mll(v_a22,v_b3),F),F),F),F),v_de,F,0),F),F));
    v_ty=(long)(li(wtl(qw(mw(wl(1000),aw(sw(mw(wl(v_a11),sw(mw(wl(v_b2),v_a33,F),mll(v_b3,v_a23),F),F),mw(wl(v_b1),v_m2,F),F),mw(wl(v_a13),sw(mll(v_a12,v_b3),mll(v_b2,v_a13),F),F),F),F),v_de,F,0),F),F));
    v_q=li(wtl(qw(mw(wl(1000000000L),aw(sw(mw(wl(v_a11),sw(mll(v_a22,v_b3),mll(v_a23,v_b2),F),F),mw(wl(v_a12),sw(mll(v_a12,v_b3),mll(v_b2,v_a13),F),F),F),mw(wl(v_b1),v_m3,F),F),F),v_de,F,0),F),F);
    v_u=li(dl(al(ml(v_ea,(long)(li(sl(v_tx,(long)(li(dl(mil(v_pb,v_q),(long)(1000000),F),F)),F),F)),F),ml(v_eb,(long)(li(al(v_ty,(long)(li(dl(mil(v_pa,v_q),(long)(1000000),F),F)),F),F)),F),F),(long)(1000000),F),F);
    v_ua=si(v_ua,li(dl(ml(v_tx,(long)(v_hueco),F),(long)(v_u),F),F),F);
    v_ub=si(v_ub,li(dl(ml(v_ty,(long)(v_hueco),F),(long)(v_u),F),F),F);
    v_uc=si(v_uc,li(dl(mil(v_q,v_hueco),(long)(v_u),F),F),F);
   }
  }
  v_lejosx=ai(v_lejosx,li(dl(sl(mil(v_ca,v_ua),mil(v_sa,v_ub),F),(long)(1000000),F),F),F);
  v_lejosy=ai(v_lejosy,li(dl(al(mil(v_sa,v_ua),mil(v_ca,v_ub),F),(long)(1000000),F),F),F);
  v_rumbo=al(v_rumbo,(long)(v_uc),F);
  v_pasos=ai(v_pasos,1,F);
  if((v_pasos==150)){
   v_nx=v_lejosx;
   v_ny=v_lejosy;
   v_nr=li(v_rumbo,F);
  }
  if((v_pasos==v_toque)){
   v_hx=v_lejosx;
   v_hy=v_lejosy;
   v_hr=li(v_rumbo,F);
  }
  if(((v_pasos==500)&&(v_tocado==0))){
   v_meneado=v_meneo;
   v_nadado=li(dl((-al(mil(si(v_lejosx,v_nx,F),f_onda(ai(di(v_nr,1000,F),1570796,F),F)),mil(si(v_lejosy,v_ny,F),f_onda(di(v_nr,1000,F),F)),F)),7000000000L,F),F);
  }
  if((v_pasos==ai(v_toque,125,F))){
   v_q=li(dl(al(mil(si(v_lejosx,v_hx,F),f_onda(ai(di(v_hr,1000,F),1570796,F),F)),mil(si(v_lejosy,v_hy,F),f_onda(di(v_hr,1000,F),F)),F),2500000000L,F),F);
   if((v_vez==0)){
    v_suelto=(-v_q);
   }
   if((v_vez==2)){
    v_apurado=(-v_q);
   }
   if((v_vez==1)){
    v_musculo=li(dl(al(mil(si(v_lejosx,v_jx,F),f_onda(ai(di(v_jr,1000,F),1570796,F),F)),mil(si(v_lejosy,v_jy,F),f_onda(di(v_jr,1000,F),F)),F),2000000000L,F),F);
   }
  }
  if(((v_vez==1)&&(v_pasos==ai(v_toque,25,F)))){
   v_jx=v_lejosx;
   v_jy=v_lejosy;
   v_jr=li(v_rumbo,F);
  }
  v_otravez=0;
  if(((v_vez==1)&&(v_pasos==ai(v_toque,125,F)))){
   v_otravez=1;
  }
  if((v_tocado==0)){
   if((v_pasos==v_toque)){
    for(int i=0;i<n_vida;i++)EM[(3678+i)*64+LL]=EM[(0+i)*64+LL];n_vidab=n_vida;
    for(int i=0;i<n_tira;i++)EM[(3889+i)*64+LL]=EM[(1055+i)*64+LL];n_tirab=n_tira;
    for(int i=0;i<n_dobla;i++)EM[(3970+i)*64+LL]=EM[(1136+i)*64+LL];n_doblab=n_dobla;
    for(int i=0;i<n_ang;i++)EM[(3993+i)*64+LL]=EM[(1182+i)*64+LL];n_angb=n_ang;
    for(int i=0;i<n_cenx;i++)EM[(4017+i)*64+LL]=EM[(1254+i)*64+LL];n_cenxb=n_cenx;
    for(int i=0;i<n_ceny;i++)EM[(4041+i)*64+LL]=EM[(1278+i)*64+LL];n_cenyb=n_ceny;
    v_lejosxb=v_lejosx;
    v_lejosyb=v_lejosy;
    v_rumbob=li(v_rumbo,F);
   }
   if((v_pasos==525)){
    v_otravez=1;
   }
  }
  if(v_otravez){
   v_vez=ai(v_vez,1,F);
   v_tocado=1;
   v_pasos=v_toque;
   v_final=ai(v_toque,125,F);
   for(int i=0;i<n_vidab;i++)EM[(0+i)*64+LL]=EM[(3678+i)*64+LL];n_vida=n_vidab;
   for(int i=0;i<n_tirab;i++)EM[(1055+i)*64+LL]=EM[(3889+i)*64+LL];n_tira=n_tirab;
   for(int i=0;i<n_doblab;i++)EM[(1136+i)*64+LL]=EM[(3970+i)*64+LL];n_dobla=n_doblab;
   for(int i=0;i<n_angb;i++)EM[(1182+i)*64+LL]=EM[(3993+i)*64+LL];n_ang=n_angb;
   for(int i=0;i<n_cenxb;i++)EM[(1254+i)*64+LL]=EM[(4017+i)*64+LL];n_cenx=n_cenxb;
   for(int i=0;i<n_cenyb;i++)EM[(1278+i)*64+LL]=EM[(4041+i)*64+LL];n_ceny=n_cenyb;
   v_lejosx=v_lejosxb;
   v_lejosy=v_lejosyb;
   v_rumbo=(long)(v_rumbob);
   v_wc=f_onda(ai(li(dl(v_rumbo,(long)(1000),F),F),1570796,F),F);
   v_ws=f_onda(li(dl(v_rumbo,(long)(1000),F),F),F);
   v_wx=al((long)(v_lejosx),(long)(li(dl(sl(mil(v_wc,EM[(1254+1-1)*64+LL]),mil(v_ws,EM[(1278+1-1)*64+LL]),F),(long)(1000),F),F)),F);
   v_wy=ai(v_lejosy,li(dl(al(mil(v_ws,EM[(1254+1-1)*64+LL]),mil(v_wc,EM[(1278+1-1)*64+LL]),F),(long)(1000),F),F),F);
  }
 }
 if((v_pasos<v_final)&&!*F){
 EV[(0)*64+LL]=(ulong)(long)v_cuantas;EV[(1)*64+LL]=(ulong)(long)v_fibras;EV[(2)*64+LL]=(ulong)(long)v_junto;EV[(3)*64+LL]=(ulong)(long)v_fila;EV[(4)*64+LL]=(ulong)(long)n_vida;EV[(5)*64+LL]=(ulong)(long)n_manda;EV[(6)*64+LL]=(ulong)(long)n_habla;EV[(7)*64+LL]=(ulong)(long)n_fijo;EV[(8)*64+LL]=(ulong)(long)n_freno;EV[(9)*64+LL]=(ulong)(long)n_tira;EV[(10)*64+LL]=(ulong)(long)n_dobla;EV[(11)*64+LL]=(ulong)(long)n_pide;EV[(12)*64+LL]=(ulong)(long)n_ang;EV[(13)*64+LL]=(ulong)(long)n_cose;EV[(14)*64+LL]=(ulong)(long)n_sene;EV[(15)*64+LL]=(ulong)(long)n_cenx;EV[(16)*64+LL]=(ulong)(long)n_ceny;EV[(17)*64+LL]=(ulong)(long)n_eraa;EV[(18)*64+LL]=(ulong)(long)n_erax;EV[(19)*64+LL]=(ulong)(long)n_eray;EV[(20)*64+LL]=(ulong)(long)v_ia;EV[(21)*64+LL]=(ulong)(long)v_k;EV[(22)*64+LL]=(ulong)(long)n_sirve;EV[(23)*64+LL]=(ulong)(long)n_fibra;EV[(24)*64+LL]=(ulong)(long)n_moyen;EV[(25)*64+LL]=(ulong)(long)n_mhasta;EV[(26)*64+LL]=(ulong)(long)v_van;EV[(27)*64+LL]=(ulong)(long)v_ja;EV[(28)*64+LL]=(ulong)(long)n_viva;EV[(29)*64+LL]=(ulong)(long)n_oyen;EV[(30)*64+LL]=(ulong)(long)n_ohasta;EV[(31)*64+LL]=(ulong)(long)n_grita;EV[(32)*64+LL]=(ulong)(long)v_hasta;EV[(33)*64+LL]=(ulong)(long)v_vivas;EV[(34)*64+LL]=(ulong)(long)v_firmes;EV[(35)*64+LL]=(ulong)(long)v_ca;EV[(36)*64+LL]=(ulong)(long)v_ma;EV[(37)*64+LL]=(ulong)(long)v_pasos;EV[(38)*64+LL]=(ulong)(long)v_final;EV[(39)*64+LL]=(ulong)(long)v_va;EV[(40)*64+LL]=(ulong)(long)v_meneo;EV[(41)*64+LL]=(ulong)(long)v_meneado;EV[(42)*64+LL]=(ulong)(long)v_vez;EV[(43)*64+LL]=(ulong)(long)v_musculo;EV[(44)*64+LL]=(ulong)(long)v_jx;EV[(45)*64+LL]=(ulong)(long)v_jy;EV[(46)*64+LL]=(ulong)(long)v_jr;EV[(47)*64+LL]=(ulong)(long)v_tocado;EV[(48)*64+LL]=(ulong)(long)v_lejosx;EV[(49)*64+LL]=(ulong)(long)v_lejosy;EV[(50)*64+LL]=(ulong)(long)v_rumbo;EV[(51)*64+LL]=(ulong)(long)n_vidab;EV[(52)*64+LL]=(ulong)(long)n_tirab;EV[(53)*64+LL]=(ulong)(long)n_doblab;EV[(54)*64+LL]=(ulong)(long)n_angb;EV[(55)*64+LL]=(ulong)(long)n_cenxb;EV[(56)*64+LL]=(ulong)(long)n_cenyb;EV[(57)*64+LL]=(ulong)(long)v_lejosxb;EV[(58)*64+LL]=(ulong)(long)v_lejosyb;EV[(59)*64+LL]=(ulong)(long)v_rumbob;EV[(60)*64+LL]=(ulong)(long)v_nx;EV[(61)*64+LL]=(ulong)(long)v_ny;EV[(62)*64+LL]=(ulong)(long)v_nr;EV[(63)*64+LL]=(ulong)(long)v_hx;EV[(64)*64+LL]=(ulong)(long)v_hy;EV[(65)*64+LL]=(ulong)(long)v_hr;EV[(66)*64+LL]=(ulong)(long)v_wx;EV[(67)*64+LL]=(ulong)(long)v_wy;EV[(68)*64+LL]=(ulong)(long)v_wc;EV[(69)*64+LL]=(ulong)(long)v_ws;EV[(70)*64+LL]=(ulong)(long)v_nadado;EV[(71)*64+LL]=(ulong)(long)v_suelto;EV[(72)*64+LL]=(ulong)(long)v_apurado;EV[(73)*64+LL]=(ulong)(long)v_ra;EV[(74)*64+LL]=(ulong)(long)v_q;EV[(75)*64+LL]=(ulong)(long)v_sale;EV[(76)*64+LL]=(ulong)(long)v_ad;EV[(77)*64+LL]=(ulong)(long)v_at;EV[(78)*64+LL]=(ulong)(long)v_u;EV[(79)*64+LL]=(ulong)(long)v_pa;EV[(80)*64+LL]=(ulong)(long)v_pb;EV[(81)*64+LL]=(ulong)(long)v_mb;EV[(82)*64+LL]=(ulong)(long)v_sa;EV[(83)*64+LL]=(ulong)(long)v_a11;EV[(84)*64+LL]=(ulong)(long)v_a12;EV[(85)*64+LL]=(ulong)(long)v_a13;EV[(86)*64+LL]=(ulong)(long)v_a22;EV[(87)*64+LL]=(ulong)(long)v_a23;EV[(88)*64+LL]=v_a33.s0;EV[(89)*64+LL]=v_a33.s1;EV[(90)*64+LL]=v_a33.s2;EV[(91)*64+LL]=(ulong)(long)v_b1;EV[(92)*64+LL]=(ulong)(long)v_b2;EV[(93)*64+LL]=(ulong)(long)v_b3;EV[(94)*64+LL]=(ulong)(long)v_fxx;EV[(95)*64+LL]=(ulong)(long)v_fxy;EV[(96)*64+LL]=(ulong)(long)v_fyy;EV[(97)*64+LL]=(ulong)(long)v_ua;EV[(98)*64+LL]=(ulong)(long)v_ub;EV[(99)*64+LL]=(ulong)(long)v_tx;EV[(100)*64+LL]=(ulong)(long)v_ty;EV[(101)*64+LL]=(ulong)(long)v_ea;EV[(102)*64+LL]=(ulong)(long)v_eb;EV[(103)*64+LL]=v_m1.s0;EV[(104)*64+LL]=v_m1.s1;EV[(105)*64+LL]=v_m1.s2;EV[(106)*64+LL]=v_m2.s0;EV[(107)*64+LL]=v_m2.s1;EV[(108)*64+LL]=v_m2.s2;EV[(109)*64+LL]=v_m3.s0;EV[(110)*64+LL]=v_m3.s1;EV[(111)*64+LL]=v_m3.s2;EV[(112)*64+LL]=v_de.s0;EV[(113)*64+LL]=v_de.s1;EV[(114)*64+LL]=v_de.s2;EV[(115)*64+LL]=(ulong)(long)v_uc;EV[(116)*64+LL]=(ulong)(long)v_hueco;EV[(117)*64+LL]=(ulong)(long)v_otravez;*FALTA=1;return wl(0);}
 if((v_tocado==0)){
  v_apurado=v_suelto;
 }
 v_ea=(long)(v_musculo);
 v_eb=(long)((-v_apurado));
 v_apurado=0;
 if(((v_ea>(long)(0))&&(v_eb>(long)(0)))){
  v_apurado=(-f_raiz(li(ml(v_ea,v_eb,F),F),F));
 }
 return aw(aw(aw(mw(aw(aw(mll(al(al(mil(ai(v_nadado,5000000,F),10000000),(long)(v_suelto),F),(long)(5000000),F),10000000),wl(v_apurado),F),wl(5000000),F),wl(1000000000000L),F),wl(mil(li(al(v_ea,(long)(500000),F),F),1000000)),F),wl(v_eb),F),wl(500000),F);
}
__kernel void prepara(__global const int*claves,__global const int*marca,__global const int*hijos,int kk,__global int*r){
 int i=get_global_id(0);__global int*x=r+i*1899;for(int a=0;a<1899;a++)x[a]=0;
 for(int k=0;k<kk;k++){int v=hijos[i*kk+k];if(v==0)continue;int donde=claves[k*3],bit=claves[k*3+1],que=claves[k*3+2];
  if(donde>16){int a=(donde-17)*9+que-1;if(a<1899)x[a]+=v;}else for(int ia=0;ia<211;ia++)if(donde==0||marca[ia*17+donde]==bit)x[ia*9+que-1]+=v;}}
__kernel void arranca(__global const int*oye,__global const int*moye,__global const int*codo,__global const int*nariz,__global const int*mcodo,__global const int*mlado,__global const int*rasgos,__global const int*jobs,__global int*out,__global int*em,__global ulong*ev,__global int*falta){
 int g=get_global_id(0),F=0,G=0,FA=0;__global const int*j=jobs+g*4;wide r=f_arranca(rasgos+j[0]*1899,oye,moye,codo,nariz,mcodo,mlado,j[1],j[2],j[3],&F,em+(g/64)*260160,ev+(g/64)*7552,&FA);if(FA){out[g*6+5]=2;*falta=1;return;}
 wide a=qw(r,wl(1000000000000L),&G,0);long b=(long)qw(r,wl(1000000000000L),&G,1).s0;__global int*o=out+g*6;
 o[0]=(int)((long)qw(a,wl(100000000000000L),&G,0).s0-5000000);long c=(long)qw(a,wl(100000000000000L),&G,1).s0;o[1]=(int)(c/10000000-5000000);o[2]=(int)(c%10000000-5000000);
 o[3]=(int)(b/1000000-500000);o[4]=(int)(b%1000000-500000);o[5]=F!=0;}
__kernel void sigue(__global const int*oye,__global const int*moye,__global const int*codo,__global const int*nariz,__global const int*mcodo,__global const int*mlado,__global const int*rasgos,__global const int*jobs,__global int*out,__global int*em,__global ulong*ev,__global int*falta){
 int g=get_global_id(0),F=0,G=0,FA=0;if(out[g*6+5]!=2)return;__global const int*j=jobs+g*4;wide r=f_nado(rasgos+j[0]*1899,oye,moye,codo,nariz,mcodo,mlado,j[1],j[2],j[3],&F,em+(g/64)*260160,ev+(g/64)*7552,&FA);if(FA){out[g*6+5]=2;*falta=1;return;}
 wide a=qw(r,wl(1000000000000L),&G,0);long b=(long)qw(r,wl(1000000000000L),&G,1).s0;__global int*o=out+g*6;
 o[0]=(int)((long)qw(a,wl(100000000000000L),&G,0).s0-5000000);long c=(long)qw(a,wl(100000000000000L),&G,1).s0;o[1]=(int)(c/10000000-5000000);o[2]=(int)(c%10000000-5000000);
 o[3]=(int)(b/1000000-500000);o[4]=(int)(b%1000000-500000);o[5]=F!=0;}
