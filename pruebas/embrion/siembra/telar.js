// nerves from genes. A gene is a feeling and how much it counts; a neuron ties itself to the ones that weigh least. Nothing here knows a name
const fs=require('fs');const {hash}=require('./cuerpo.js');
const S=['lejos','lejos del espejo','lejos a lo largo','lejos a lo ancho','edad distinta','parentesco lejano','camino final distinto','la otra nacio tarde','la otra esta atras','la otra esta honda','hilos que ya tiene la otra','vecinas en comun','del otro lado','lejos a lo alto'];
const fix=s=>s.replace(/^([A-Z]{2})(\d)$/,'$10$2');const W=new Set(),deg=new Set();for(const l of fs.readFileSync(__dirname+'/../datos/nervios.csv','utf8').replace(/\r/g,'').trim().split('\n').slice(1)){const [a,b]=l.split(',').map(s=>s.trim());if(a!==b){W.add([a,b].sort().join('|'));deg.add(a);deg.add(b)}}
const klass=s=>{let k=s.replace(/\d+$/,'');if(/[LR]$/.test(k)&&k.length>3)k=k.slice(0,-1);if(/[DV]$/.test(k)&&k.length>3)k=k.slice(0,-1);return k};
function field(c,rnd){// rnd: shuffle the map (control)
 const N=c.filter(q=>q.n.kind==='neurona').map(q=>({x:q.x,y:q.y,z:q.z,b:q.b,id:q.n.id,name:fix(q.n.name)}));N.forEach(a=>{a.in=deg.has(a.name)});const n=N.length,F=S.map(()=>new Float32Array(n*n));
 for(let i=0;i<n;i++)for(let j=0;j<n;j++){if(i===j)continue;const a=N[i],b=N[j],o=i*n+j,dx=b.x-a.x,dy=b.y-a.y,dz=b.z-a.z;let k=0;while(a.id[k]===b.id[k])k++;let e=0;while(e<5&&a.id[a.id.length-1-e]===b.id[b.id.length-1-e])e++;
  F[0][o]=Math.hypot(dx,dy,dz)/5;F[1][o]=Math.hypot(dx,b.y+a.y,dz)/5;F[2][o]=Math.abs(dx)/5;F[3][o]=Math.abs(dy)/3;F[4][o]=Math.abs(a.b-b.b)/.3;F[5][o]=(a.id.length+b.id.length-2*k)*40;F[6][o]=(5-e)*200;F[7][o]=(b.b-180)/.3;F[8][o]=(b.x+2500)/5;F[9][o]=1000-Math.hypot(b.y,b.z)/1.5;F[12][o]=a.y*b.y<0?1000:0;F[13][o]=Math.abs(dz)/3}
 const who=N.map((_,i)=>i).filter(i=>N[i].in),perm=who.slice();if(rnd)for(let i=perm.length-1;i>0;i--){const j=Math.floor(rnd()*(i+1));[perm[i],perm[j]]=[perm[j],perm[i]]}
 const nm=[];who.forEach((i,k)=>nm[i]=N[perm[k]].name);const real=new Int8Array(n*n).fill(-1),half=new Int8Array(n*n);const tot=[0,0],hit=[0,0];
 for(const i of who)for(const j of who)if(i<j){const o=i*n+j;const r=W.has([nm[i],nm[j]].sort().join('|'))?1:0;let hi=hash('neurona'+klass(nm[i]))&1,h=hash('neurona'+klass(nm[j]))&1;if(h!==hi)continue;if(process.env.VUELTA)h^=1;real[o]=r;half[o]=h;tot[h]++;hit[h]+=r}
 return {N,n,F,real,half,tot,hit}}
function weave(f,g){const {n,F,N}=f,D=new Float32Array(n),C=new Float32Array(n*n),M=new Uint8Array(n*n),adj=N.map(()=>[]);const ord=N.map((_,i)=>i);const key={0:a=>N[a].b,1:a=>-N[a].b,2:a=>N[a].x,3:a=>-N[a].x}[g.orden];ord.sort((a,b)=>key(a)-key(b)||a-b);
 const st=g.genes.filter(q=>q[0]!==10&&q[0]!==11),wd=g.genes.filter(q=>q[0]===10).reduce((a,q)=>a+q[1],0),wc=g.genes.filter(q=>q[0]===11).reduce((a,q)=>a+q[1],0);
 const E=[];const base=new Float32Array(n*n);for(const [s,w] of st){const v=F[s];for(let o=0;o<n*n;o++)base[o]+=w*v[o]}
 // by rounds: one thread each time, so that all of them grow together
 for(let r=0;r<g.hilos;r++)for(const i of ord){let best=1e18,at=-1;for(let j=0;j<n;j++){if(j===i||M[i*n+j])continue;const v=base[i*n+j]+wd*D[j]*30+wc*C[i*n+j]*60;if(v<best){best=v;at=j}}if(at<0)continue;M[i*n+at]=M[at*n+i]=1;for(const q of adj[i])if(q!==at){C[q*n+at]++;C[at*n+q]++}for(const q of adj[at])if(q!==i){C[q*n+i]++;C[i*n+q]++}adj[i].push(at);adj[at].push(i);D[i]++;D[at]++;E.push(i<at?[i,at]:[at,i])}
 return E}
// how much better than luck: 0 is luck, 1 is the whole map and nothing else
function judge(f,E){const m=[0,0],h=[0,0];for(const [i,j] of E){const o=i*f.n+j;if(f.real[o]<0)continue;m[f.half[o]]++;h[f.half[o]]+=f.real[o]}return [0,1].map(k=>{const T=f.tot[k],R=f.hit[k],a=h[k]*T-m[k]*R,b=Math.sqrt(m[k]*(T-m[k])*R*(T-R));return {nota:b?a/b:0,acierto:h[k]/m[k]||0,hilos:m[k],azar:R/T}})}
module.exports={S,field,weave,judge,klass};
