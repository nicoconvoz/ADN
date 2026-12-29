#ifdef V
#define ADD(a,b) add_v(a,b,&bad)
#define MUL(a,b) mul_v(a,b,&bad)
long add_v(long a,long b,int *bad){long r=a+b;*bad|=(((a^r)&(b^r))<0);return r;}
long mul_v(long a,long b,int *bad){long r=a*b;*bad|=(mul_hi(a,b)!=(r>>63));return r;}
#else
#define ADD(a,b) ((a)+(b))
#define MUL(a,b) ((a)*(b))
#endif
__kernel void job(__global const int *oyen, __global long *res){
  long vida[211], manda[211], grita[211]; int bad=0; long s=get_global_id(0)+1;
  for(int i=1;i<=211;i++) vida[i-1]=((i*7919L+s*104729L)%2001-1000)*100;
  for(int p=0;p<PASOS;p++){
    for(int i=1;i<=211;i++){
      long c=vida[i-1],q;
      if(c>=3000000)q=1000000; else if(c<=-3000000)q=-1000000;
      else{long y=c/1000,yy=MUL(y,y);q=MUL(MUL(y,ADD(27000000,yy)),1000)/ADD(27000000,MUL(9,yy));}
      manda[i-1]=q; grita[i-1]=MUL((long)((i*37)%21-10),q);
    }
    int k=0;
    for(int i=1;i<=211;i++){
      long sale=0;
      for(int j=0;j<5;j++) sale=ADD(sale,grita[oyen[k++]]);
      sale=ADD(ADD(MUL(sale,1000)/2236,(i%7-3)*1000000L),MUL((long)(i%5-2),manda[i-1]));
      long v=vida[i-1];
      vida[i-1]=ADD(v,MUL(ADD(sale/40,-v),40)/(5*(40+i%9)));
    }
  }
  long t=0; for(int i=1;i<=211;i++) t=ADD(MUL(t,31),vida[i-1])%1000000007L;
  res[s-1]=bad?0x7fffffffffffffffL:t;
}
