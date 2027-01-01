// the flight in the dark written apart, to check the ADN one: node testigo_vuelo.js mix brakes gain seed
const fs=require('fs'),L=f=>Int32Array.from(fs.readFileSync('datos/'+f+'.txt','utf8').trim().split(/\s+/),Number);const [mix,br,gain,seed]=process.argv.slice(2).map(Number);
const D=L('desde'),W=L('fuerza'),P=L('entrada'),O=L('salida'),H=L('hacia'),N=P.length,M=H.length,q=(x,y)=>Math.trunc(x/y);let a=seed;const r=()=>(a=(Math.imul(a,1103515245)+12345)&0x7fffffff)>>16;
if(mix)for(let k=M;k>1;k--){const hi=r(),u=(hi*32768+r())%k,v=H[k-1];H[k-1]=H[u];H[u]=v}
const In=new Float64Array(N);for(let k=0;k<M;k++)In[H[k]-1]+=W[k];a=seed;const S=new Int8Array(N);for(let i=0;i<N;i++)S[i]=r()%100<br&&P[i]===0?-1:1;
const sq=x=>{if(x>=3e6)return 1e6;const y=q(x,1000);return Number(BigInt(y)*(27000000n+BigInt(y*y))*1000n/(27000000n+9n*BigInt(y*y)))};
const of=c=>[...O.keys()].filter(i=>O[i]===c),G=[61,62,51,52].map(of);
for(const c of[21,22,51,52]){const V=new Float64Array(N),B=new Float64Array(N);let turn=0,s=[0,0,0,0];for(let p=1;p<=75;p++){const E=new Float64Array(N);for(let i=0;i<N;i++)if(B[i]>0)for(let k=D[i]-1;k<D[i+1]-1;k++)E[H[k]-1]+=S[i]*B[i]*W[k];
for(let i=0;i<N;i++){let e=E[i]?q(E[i]*gain,In[i]*100):0;if(p<=25&&P[i]===c)e+=2e6;if(e||V[i]){V[i]+=q(e-V[i],5);B[i]=V[i]>0?sq(V[i]):0}}
const m=G.map(g=>q(g.reduce((x,i)=>x+B[i],0),g.length));turn+=q((m[0]-m[1])*349,1000);m.forEach((x,j)=>s[j]+=x);if(p%25===0){let n=0;for(const x of B)if(x>=1e5)n++;console.log(c,p,n,...s.map(x=>q(x,25)),turn);s=[0,0,0,0]}}}
