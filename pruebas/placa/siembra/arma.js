// the worm for the card, with the kernel that turns genes into cells and the one that swims
const fs=require('fs');const D=__dirname+'/';let s=fs.readFileSync(D+'nado.cl','utf8');const i=s.indexOf('__kernel void job(');s=s.slice(0,i)+`__kernel void prepara(__global const int*claves,__global const int*marca,__global const int*hijos,int kk,__global int*r){
 int i=get_global_id(0);__global int*x=r+i*1899;for(int a=0;a<1899;a++)x[a]=0;
 for(int k=0;k<kk;k++){int v=hijos[i*kk+k];if(v==0)continue;int donde=claves[k*3],bit=claves[k*3+1],que=claves[k*3+2];
  if(donde>16){int a=(donde-17)*9+que-1;if(a<1899)x[a]+=v;}else for(int ia=0;ia<211;ia++)if(donde==0||marca[ia*17+donde]==bit)x[ia*9+que-1]+=v;}}
__kernel void job(__global const int*oye,__global const int*moye,__global const int*codo,__global const int*nariz,__global const int*mcodo,__global const int*mlado,__global const int*rasgos,__global const int*jobs,__global int*out){
 int g=get_global_id(0),F=0,G=0;__global const int*j=jobs+g*4;wide r=f_nado(rasgos+j[0]*1899,oye,moye,codo,nariz,mcodo,mlado,j[1],j[2],j[3],&F);
 wide a=qw(r,wl(1000000000000L),&G,0);long b=(long)qw(r,wl(1000000000000L),&G,1).s0;__global int*o=out+g*6;
 o[0]=(int)((long)qw(a,wl(100000000000000L),&G,0).s0-5000000);long c=(long)qw(a,wl(100000000000000L),&G,1).s0;o[1]=(int)(c/10000000-5000000);o[2]=(int)(c%10000000-5000000);
 o[3]=(int)(b/1000000-500000);o[4]=(int)(b%1000000-500000);o[5]=F!=0;}
`;fs.writeFileSync(D+'../piso15/nado.cl',s);for(let k=0;k<6;k++)fs.copyFileSync(D+`b${k}.bin`,D+`../piso15/b${k}.bin`);
