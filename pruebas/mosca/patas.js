// what legs and wings do while a wall touches the hairs, and after it lets go: node patas.js mix seed brakes gain
const fs=require('fs'),L=f=>Int32Array.from(fs.readFileSync('datos/'+f+'.txt','utf8').trim().split(/\s+/),Number);const [mix,seed,br,gain]=process.argv.slice(2).map(Number);
const D=L('desde'),W=L('fuerza'),P=L('entrada'),O=L('salida'),H=L('hacia'),N=P.length,M=H.length;let a=seed;const r=()=>(a=(Math.imul(a,1103515245)+12345)&0x7fffffff)>>16;
if(mix)for(let k=M;k>1;k--){const hi=r(),u=(hi*32768+r())%k,v=H[k-1];H[k-1]=H[u];H[u]=v}
const In=new Float64Array(N);for(let k=0;k<M;k++)In[H[k]-1]+=W[k];a=seed;const S=new Int8Array(N);for(let i=0;i<N;i++)S[i]=r()%100<br&&P[i]===0?-1:1;
const sq=x=>x>=3?1:x*(27+x*x)/(27+9*x*x),of=c=>[...O.keys()].filter(i=>O[i]===c),G=[61,62,51,52].map(of);
let V=new Float64Array(N),B=new Float64Array(N);const E=new Float64Array(N);const step=f=>{E.fill(0);for(let i=0;i<N;i++)if(B[i]>0){const h=S[i]*B[i],z=D[i+1]-1;for(let k=D[i]-1;k<z;k++)E[H[k]-1]+=h*W[k]}for(let i=0;i<N;i++){const e=(E[i]?gain/100*E[i]/In[i]:0)+(f[P[i]]||0);V[i]+=(e-V[i])/5;B[i]=V[i]>0?sq(V[i]):0}return G.map(g=>g.reduce((x,i)=>x+B[i],0)/g.length)};


const even={11:1,12:1},hair=(s,x)=>({[50+s]:x,[60+s]:x,[70+s]:x,[90+s]:x,[110+s]:x}),w=f=>{const s=[0,0];for(let p=1;p<=50;p++){const m=step({...even,...f});s[0]+=m[0];s[1]+=m[1]}return s};
for(let p=0;p<200;p++)step(even);const V0=V.slice(),B0=B.slice();const n=s=>[...P].filter(x=>[50+s,60+s,70+s,90+s,110+s].includes(x)).length;console.log('mezcla',mix,'sorteo',seed,'frenos',br,'fuerza',gain,'pelos',n(1),n(2));let b;

const f=(s,j)=>'alas '+(s[0]/C[0]).toFixed(1)+' '+(s[1]/C[1]).toFixed(1)+' patas '+(s[2]/C[2]).toFixed(1)+' '+(s[3]/C[3]).toFixed(1);const C=[0,0,0,0];for(let p=0;p<25;p++)step(even).forEach((x,j)=>C[j]+=x);console.log('  tranquila, milesimas:',C.map(x=>(x*40).toFixed(2)).join(' '));const V1=V.slice(),B1=B.slice();
const both=x=>({...hair(1,x),...hair(2,x)}),T={'de frente .5':both(.5),'izquierda 1':hair(1,1),'derecha 1':hair(2,1),'izquierda .3':hair(1,.3)};for(const k in T){V=V1.slice();B=B1.slice();const o=[];for(const [n,g] of[[5,1],[5,1],[15,1],[25,1],[25,0],[50,0]]){const s=[0,0,0,0];for(let p=0;p<n;p++)step({...even,...(g?T[k]:{})}).forEach((x,j)=>s[j]+=x*25/n);o.push(f(s))}console.log('  '+k.padEnd(13),o.join(' | '))}
