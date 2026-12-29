const T=x=>BigInt(x),L=require('fs').readFileSync('ver.txt','utf8').split(/\r?\n/),get=n=>L.find(l=>l.startsWith('@'+n+' ')).replace(/[()\[\],]/g,' ').trim().split(/\s+/).slice(1).map(Number);
const oye=get('oye'),marca=get('marca'),codo=get('codo'),nariz=get('nariz'),N=codo.length,fila=oye.length/N,t=Math.trunc;const rz=n=>{let r=Math.floor(Math.sqrt(n));while(r*r>n)r--;while((r+1)*(r+1)<=n)r++;return r};
const let_=(c,x,y)=>({1:()=>x+y,2:()=>x-y,3:()=>t(x*y/100),4:()=>y?t(x*100/y):0,5:()=>y?x%y:0,6:()=>x<y?100:0,7:()=>x>y?100:0,8:()=>x===y?100:0,9:()=>x!==y?100:0,10:()=>x>0&&y>0?100:0,11:()=>x>0||y>0?100:0,12:()=>x<=0?100:0,13:()=>x>0?y:0,15:()=>x>0?rz(x*100):0}[c]());
let n=0,mal=0,usa={},g=null;for(const l of L){if(l.startsWith('@g'))g=l.trim().split(/\s+/).slice(1).map(Number);if(!l.startsWith('@f'))continue;const f=l.replace(/[()\[\],]/g,' ').trim().split(/\s+/).slice(1).map(Number),r=Array(N*9).fill(0);
const quien=(d,b)=>{const o=[];for(let i=0;i<N;i++)if(d>16?i===d-17:d===0||marca[i*17+d]===b)o.push(i);return o};
for(let k=0;k<g.length;k+=4)if(g[k+2]<10)for(const i of quien(g[k],g[k+1]))r[i*9+g[k+2]-1]+=g[k+3];
const a=r.slice(),mira=(q,i)=>q===0?100:q<10?a[i*9+q-1]:q===10?t(codo[i]*100/23):q===11?nariz[i]*100:q===12?marca[i*17+15]*200-100:a[(oye[i*fila]-1)*9+q-21];
for(let k=0;k<g.length;k+=4){const q=g[k+2];if(q<10)continue;const c=t(q/1e6),d=t(q/1e4)%100,x=t(q/100)%100,y=q%100;usa[c]=(usa[c]||0)+1;for(const i of quien(g[k],g[k+1])){const X=mira(x,i),Y=mira(y,i);const z=c===14?(Y>0?X-a[i*9+d-1]:0):let_(c,X,Y);r[i*9+d-1]+=t(z*g[k+3]/100)}}
n++;if(r.length!==f.length||r.some((v,i)=>v!==f[i]))mal++}
console.log('cuerpos',n,'mal',mal,'letras usadas',JSON.stringify(usa));
