// the same sum written apart, to check the ADN one: node testigo.js mix brakes gain seed steps
const fs=require('fs'),L=f=>Int32Array.from(fs.readFileSync('datos/'+f+'.txt','utf8').trim().split(' '),Number);const [mix,br,gain,seed,steps]=process.argv.slice(2).map(Number);
const D=L('desde'),W=L('fuerza'),Z=L('zona'),P=L('puerta');let H=L('hacia');const N=Z.length,M=H.length;let a=7;const r=()=>a=(Math.imul(a,1103515245)+12345)&0x7fffffff,q=(x,y)=>Math.trunc(x/y);
if(mix)for(let k=M;k>1;k--){const hi=r()>>16,u=(hi*32768+(r()>>16))%k,v=H[k-1];H[k-1]=H[u];H[u]=v}
const In=new Float64Array(N);for(let k=0;k<M;k++)In[H[k]-1]+=W[k];a=seed;const S=new Int8Array(N);for(let i=0;i<N;i++)S[i]=(r()>>16)%100<br&&P[i]===0?-1:1;
const sq=x=>{if(x>=3e6)return 1e6;const y=q(x,1000);return Number(BigInt(y)*(27000000n+BigInt(y*y))*1000n/(27000000n+9n*BigInt(y*y)))};
for(let t=1;t<=3;t++){let c=0;const T=new Uint8Array(N);for(let i=0;i<N;i++)if(P[i]===(t===3?5:2)){c++;if(c%2===t%2)T[i]=1}const V=new Float64Array(N),B=new Float64Array(N);
for(let s=1;s<=steps;s++){const E=new Float64Array(N);for(let i=0;i<N;i++)if(B[i]>0)for(let k=D[i]-1;k<D[i+1]-1;k++)E[H[k]-1]+=S[i]*B[i]*W[k];for(let i=0;i<N;i++){let e=E[i]?q(E[i]*gain,In[i]*100):0;if(s<=25&&T[i])e+=2e6;if(e||V[i]){V[i]+=q(e-V[i],5);B[i]=V[i]>0?sq(V[i]):0}}
if([5,25,50,200].includes(s)){const l=Array(9).fill(0);for(let i=0;i<N;i++)if(B[i]>=1e5&&!T[i]){l[Z[i]]++;l[0]++}console.log('@',mix,br,gain,seed,t,T.reduce((x,y)=>x+y,0),s,...l)}}}
