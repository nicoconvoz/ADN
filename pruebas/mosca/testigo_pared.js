// the wall written apart, to check the ADN one: node testigo_pared.js mix brakes gain seed ways
const fs=require('fs'),L=f=>Int32Array.from(fs.readFileSync('datos/'+f+'.txt','utf8').trim().split(/\s+/),Number);const [mix,br,gain,seed,ways]=process.argv.slice(2).map(Number);
const D=L('desde'),W=L('fuerza'),P=L('entrada'),O=L('salida'),H=L('hacia'),N=P.length,M=H.length,q=(x,y)=>Math.trunc(x/y),big=(x,y,z)=>Number(BigInt(x)*BigInt(y)/BigInt(z));let a=seed;const nx=()=>a=(Math.imul(a,1103515245)+12345)&0x7fffffff,r=()=>nx()>>16;
if(mix)for(let k=M;k>1;k--){const hi=r(),u=(hi*32768+r())%k,v=H[k-1];H[k-1]=H[u];H[u]=v}
const In=new Float64Array(N);for(let k=0;k<M;k++)In[H[k]-1]+=W[k];a=seed;const S=new Int8Array(N);for(let i=0;i<N;i++)S[i]=r()%100<br&&P[i]===0?-1:1;
const sq=x=>{if(x>=3e6)return 1e6;const y=q(x,1000);return Number(BigInt(y)*(27000000n+BigInt(y*y))*1000n/(27000000n+9n*BigInt(y*y)))};
const root=n=>{let s=Math.floor(Math.sqrt(n));while(s*s>n)s--;while((s+1)*(s+1)<=n)s++;return s},R=[61,62,51,52].map(c=>[...O.keys()].filter(i=>O[i]===c));
// the sine the worm uses, in millionths
const wave=g=>{g-=q(g,6283186)*6283186;if(g>3141593)g-=6283186;if(g<-3141593)g+=6283186;if(g>1570796)g=3141593-g;if(g<-1570796)g=-3141593-g;const s=q(g*g,1e6);let t=1e6-q(s,72);t=1e6-q(s*t,42e6);t=1e6-q(s*t,20e6);t=1e6-q(s*t,6e6);return q(g*t,1e6)},cosine=g=>wave(g+1570796);
const kind=P.map(u=>{const w=q(u,10);return w===1?u%10:[5,6,7,9,11].includes(w)?2+u%10:0});let V=new Float64Array(N),B=new Float64Array(N);const E=new Float64Array(N);
const brain=(el,er,hl,hr)=>{const G=[0,el,er,hl,hr];E.fill(0);for(let i=0;i<N;i++)if(B[i]>0){const h=S[i]*B[i],z=D[i+1]-1;for(let k=D[i]-1;k<z;k++)E[H[k]-1]+=h*W[k]}for(let i=0;i<N;i++){const e=(E[i]?q(E[i]*gain,In[i]*100):0)+G[kind[i]];if(e||V[i]){V[i]+=q(e-V[i],5);B[i]=V[i]>0?sq(V[i]):0}}return R.map(g=>q(g.reduce((x,i)=>x+B[i],0)*1000,g.length))};

const C=[0,0,0,0];for(let s=1;s<=200;s++){const m=brain(1e6,1e6,0,0);if(s>175)m.forEach((v,j)=>C[j]+=v)}const V0=V.slice(),B0=B.slice();console.log('=',mix,seed,...C.map(v=>q(v,25)));
for(let c=1;c<=ways;c++){V=V0.slice();B=B0.slice();a=seed*7919;nx();nx();const P2=[0,0];let t=((a>>12)%62832)*100,x=0,y=0,tx=0,ty=0,touch=0,land=0,run=0,best=0,beat=0,left=0,path=0,at;const used=[0,0];
for(let s=1;s<=375;s++){const h=[0,0];let scare=false;if(c!==3){const co=cosine(t),si=wave(t);for(const [dx,dy,f] of[[1e6,0,15e6-x],[-1e6,0,15e6+x],[0,1e6,15e6-y],[0,-1e6,15e6+y]])if(f<1e6){const g=Math.min(1e6,(1e6-f)*2),l=q(dy*co-dx*si,1e6);h[0]+=q(g*(1e6-l),2e6);h[1]+=q(g*(1e6+l),2e6)}if((tx||ty)&&c!==5)h[0]=h[1]=1e6;if(s>300&&s<=325)h[0]+=1e6;if(c!==5){const u=Math.min(...h);h[0]-=u;h[1]-=u}scare=h[0]+h[1]>0;if(c===2)h.reverse();for(const k of[0,1]){const d=h[k]-used[k];used[k]+=q(d,5);h[k]=Math.max(0,d)}}
const m=brain(1e6,1e6,h[0],h[1]).map((v,j)=>big(v,25000000,C[j])),w=q(m[0]+m[1],2);let g=Math.max(0,q(m[2]+m[3],2)-1e6);if(c===4)g=0;if(m[0]+m[1]>0)t+=q((m[0]-m[1])*125664,m[0]+m[1]);const fx=big(w,cosine(t),1e6)-tx*g,fy=big(w,wave(t),1e6)-ty*g,hold=c!==4&&((tx&&fx*tx>=0)||(ty&&fy*ty>=0)||((tx||ty)&&!scare));
if(!hold){let f=BigInt(fx)*BigInt(fx)+BigInt(fy)*BigInt(fy),r=BigInt(Math.floor(Math.sqrt(Number(f))));while(r*r>f)r--;while((r+1n)*(r+1n)<=f)r++;r=Number(r);if(r>0){const go=q(root(r*1e6),5);path+=go;x+=big(go,fx,r);y+=big(go,fy,r)}}
const e=14500000;tx=x>=e?1:x<=-e?-1:0;ty=y>=e?1:y<=-e?-1:0;if(tx)x=tx*e;if(ty)y=ty*e;if(s<=300){if(tx||ty){if(!run)land++;touch++;run++;best=Math.max(best,run)}else run=0;if(s>275)beat+=w;at=[x,y,t,run]}else if(!tx&&!ty&&!left)left=s-300}
console.log('@',mix,seed,c,land,touch,best,at[3],q(beat,25),left,t-at[2],root((x-at[0])**2+(y-at[1])**2),path,x,y,t)}
