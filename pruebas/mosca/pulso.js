// what each sense does to a fly already flying with even light: node pulso.js mix seed warm
const fs=require('fs'),L=f=>Int32Array.from(fs.readFileSync('datos/'+f+'.txt','utf8').trim().split(/\s+/),Number);const [mix,seed,warm]=process.argv.slice(2).map(Number);
const D=L('desde'),W=L('fuerza'),P=L('entrada'),O=L('salida'),H=L('hacia'),N=P.length,M=H.length;let a=seed;const r=()=>(a=(Math.imul(a,1103515245)+12345)&0x7fffffff)>>16;
if(mix)for(let k=M;k>1;k--){const hi=r(),u=(hi*32768+r())%k,v=H[k-1];H[k-1]=H[u];H[u]=v}
const In=new Float64Array(N);for(let k=0;k<M;k++)In[H[k]-1]+=W[k];a=seed;const S=new Int8Array(N);for(let i=0;i<N;i++)S[i]=r()%100<30&&P[i]===0?-1:1;
const sq=x=>x>=3?1:x*(27+x*x)/(27+9*x*x),of=c=>[...O.keys()].filter(i=>O[i]===c),G=[61,62,51,52].map(of);
let V=new Float64Array(N),B=new Float64Array(N);const E=new Float64Array(N);const step=f=>{E.fill(0);for(let i=0;i<N;i++)if(B[i]>0){const h=S[i]*B[i],z=D[i+1]-1;for(let k=D[i]-1;k<z;k++)E[H[k]-1]+=h*W[k]}for(let i=0;i<N;i++){const e=(E[i]?2*E[i]/In[i]:0)+(f[P[i]]||0);V[i]+=(e-V[i])/5;B[i]=V[i]>0?sq(V[i]):0}return G.map(g=>g.reduce((x,i)=>x+B[i],0)/g.length)};
const even={11:1,12:1};const tr=[];for(let s=1;s<=warm;s++){const m=step(even);if(s%50===0)tr.push((1e3*(m[0]+m[1])/2).toFixed(1))}console.log('mezcla',mix,'sorteo',seed,'arranque',tr.join(' '));const V0=V.slice(),B0=B.slice();
const T={pareja:{},'luz izq':{11:1,12:0},'luz der':{11:0,12:1},oscuro:{11:0,12:0},'viento izq':{111:2},'viento der':{112:2},'patas izq':{51:2},'patas der':{52:2}};const base={};
for(const n in T){V=V0.slice();B=B0.slice();const o=[];let s=[0,0],turn=0;for(let p=1;p<=50;p++){const m=step({...even,...T[n]});s[0]+=m[0];s[1]+=m[1];if(p%25===0){o.push([s[0]/25,s[1]/25]);s=[0,0]}}if(n==='pareja')base.o=o;console.log(n.padEnd(11),o.map((x,j)=>'izq x'+(x[0]/base.o[j][0]).toFixed(3)+' der x'+(x[1]/base.o[j][1]).toFixed(3)).join(' | '))}
