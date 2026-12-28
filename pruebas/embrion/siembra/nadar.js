// who swims best? The luck writes what each neuron is, by the way it came from P0; the water judges. The same contest for five nets:
//   real (the worm's map), parientas, cercanas, azar: the same number of threads; libre: the luck also writes the threads, and pays for its cable
const fs=require('fs');const {land,live,judge,cable,TRAIT,hear}=require('./agua.js');
const f=land(),n=f.n;
const map=()=>{const at=new Map(f.N.map((q,i)=>[q.name,i])),S=new Set();for(const l of fs.readFileSync(__dirname+'/../datos/nervios.csv','utf8').replace(/\r/g,'').trim().split('\n').slice(1)){const [a,b]=l.split(',').map(s=>s.trim());if(a!==b&&at.has(a)&&at.has(b))S.add(at.get(a)*n+at.get(b))}return [...S].map(k=>[Math.floor(k/n),k%n])};
const REAL=map(),M=REAL.length,PRICE=cable(f,REAL);
const by=(cost,m=M,k=1e9)=>{const o=Array.from({length:n},(_,i)=>[...Array(n).keys()].filter(j=>j!==i).map(j=>[cost(i,j),j]).sort((a,b)=>a[0]-b[0]).map(e=>e[1])),E=[];for(let r=0;r<Math.min(k,n-1)&&E.length<m;r++)for(let i=0;i<n&&E.length<m;i++)E.push([o[i][r],i]);return E};
const NET={real:()=>REAL,parientas:()=>by((i,j)=>f.kin[i*n+j]+f.dist[i*n+j]/10),cercanas:()=>by((i,j)=>f.dist[i*n+j]),azar:rnd=>by(()=>rnd())};
const wire=g=>by((i,j)=>g.hilo[0]*f.kin[i*n+j]/20+g.hilo[1]*f.dist[i*n+j]+g.hilo[2]*(f.X[j]-f.X[i])+(f.Z[i]>0!==f.Z[j]>0?g.hilo[3]/4:0),1e9,g.hilos);
const note=r=>r.swim>0?r.swim+Math.max(-r.swim,Math.min(r.swim,r.flee)):r.swim;
module.exports={f,NET,REAL,M,PRICE,by,wire,note};
if(require.main===module){const [,,nets,seeds,ms0]=process.argv;for(const net of nets.split(','))for(const seed of seeds.split(',').map(Number)){let s=seed*7919+17;const rnd=()=>{s=(s+0x6D2B79F5)|0;let t=Math.imul(s^s>>>15,1|s);t=t+Math.imul(t^t>>>7,61|t)^t;return((t^t>>>14)>>>0)/4294967296},R=(a,b)=>a+Math.floor(rnd()*(b-a+1));
 const free=net==='libre',fixed=free?null:NET[net](rnd);const gene=()=>[rnd()<.25?0:R(1,16),R(0,1),R(0,TRAIT.length-1),R(1,9)*(rnd()<.5?-1:1)];const nudge=(v,a,b,d)=>Math.max(a,Math.min(b,v+R(-d,d)));
 const born=()=>({hilo:[R(-9,9),R(-9,9),R(-9,9),R(-9,9)],hilos:R(1,10),genes:Array.from({length:R(3,14)},gene)});
 const child=(a,b)=>{const i=R(0,a.genes.length),j=R(0,b.genes.length);let t=(rnd()<.5?a.genes.slice(0,i).concat(b.genes.slice(j)):a.genes).map(e=>rnd()<.06?gene():rnd()<.2?[e[0],e[1],e[2],nudge(e[3],-9,9,3)]:e);if(rnd()<.3)t.splice(R(0,t.length),0,gene());if(t.length>1&&rnd()<.25)t.splice(R(0,t.length-1),1);t=t.filter(e=>e[3]);if(!t.length)t=[gene()];const p=rnd()<.5?a:b;return {hilo:p.hilo.map(v=>rnd()<.12?R(-9,9):v),hilos:rnd()<.2?nudge(p.hilos,1,16,1):p.hilos,genes:t}};
 const t0=Date.now(),P=[];let c=0;const one=g=>{const th=free?wire(g):fixed;let r=judge(f,th,g.genes),m=note(r);if(m>0&&(P.length<30||m>P[P.length-1].m)){const q=judge(f,th,g.genes,[3,4,5,6]);r={swim:Math.min(r.swim,q.swim),flee:Math.min(r.flee,q.flee)};m=note(r)}if(free&&m>0)m/=1+cable(f,th)/PRICE;c++;P.push({g,m,r});P.sort((a,b)=>b.m-a.m);if(P.length>30)P.pop()};
 // feedback (Nicolas): the best of every sowing so far, of any net, go back to the soil and are judged again here
 const broth=process.env.CALDO?fs.readdirSync(__dirname).filter(x=>/^s_.*json$/.test(x)).flatMap(x=>{const o=JSON.parse(fs.readFileSync(__dirname+'/'+x));return o.P.slice(0,4).map(p=>p.g)}):[];for(const g of broth)one(g);
 while(Date.now()-t0<+ms0*1000){if(c<100&&!broth.length||rnd()<.05)one(born());else one(child(P[R(0,P.length-1)*rnd()|0].g,P[R(0,P.length-1)].g))}
 const b=P[0],th=free?wire(b.g):fixed,far=judge(f,th,b.g.genes,[11,12,13,14,15,16]);console.log(net.padEnd(10),seed,'semillas',String(c).padStart(5),`| nada ${b.r.swim.toFixed(4)} huye ${b.r.flee.toFixed(4)} | con otros seis comienzos: nada ${far.swim.toFixed(4)} huye ${far.flee.toFixed(4)} | hilos ${th.length} cable ${cable(f,th).toFixed(0)}`,free?`hilo ${b.g.hilo} x${b.g.hilos}`:'','| genes',b.g.genes.length);fs.writeFileSync(__dirname+'/s_'+net+seed+'.json',JSON.stringify({net,seed,threads:th,P}))}}
