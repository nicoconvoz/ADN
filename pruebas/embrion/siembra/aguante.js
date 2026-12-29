// a living thing does not break for one wire more. Every beginning has its own wiring, from 14 to 18 kin for each neuron, and its own moment for the touch:
//   node aguante.js <lineage> <warm: 1 feeds on every sowing before, 0 starts from nothing> <rounds> <seconds a round>
const fs=require('fs');const {f,by}=require('./nadar.js');const {judge,TRAIT}=require('./agua.js');const [,,name,warm,rounds,sec]=process.argv;
const net=k=>net[k]||(net[k]=by((i,j)=>f.kin[i*f.n+j]+f.dist[i*f.n+j]/10,1e9,k));const KIN=seed=>14+seed%5;
// two trials for each beginning, to swim and to flee. Until all are passed what counts is how many; only then how fast. 5e-4 is where the judge says it swims
const trial=(genes,seeds,r={swim:1e9,flee:1e9,ok:0,n:0})=>{for(const s of seeds){const q=judge(f,net(KIN(s)),genes,[s]);r={swim:Math.min(r.swim,q.swim),flee:Math.min(r.flee,q.flee),ok:r.ok+(q.swim>=5e-4)+q.ok,n:r.n+2}}return r};
const note=r=>r.ok<r.n?5e-4*r.ok/r.n:r.swim+Math.min(r.flee,r.swim);
module.exports={trial,net,note};
if(require.main===module){let s=name.charCodeAt(0)*7919+17;const rnd=()=>{s=(s+0x6D2B79F5)|0;let t=Math.imul(s^s>>>15,1|s);t=t+Math.imul(t^t>>>7,61|t)^t;return((t^t>>>14)>>>0)/4294967296},R=(a,b)=>a+Math.floor(rnd()*(b-a+1));
 const nudge=(v,a,b,d)=>Math.max(a,Math.min(b,v+R(-d,d))),gene=()=>[rnd()<.25?0:R(1,16),R(0,1),R(0,TRAIT.length-1),R(1,9)*(rnd()<.5?-1:1)];
 const child=(a,b)=>{const i=R(0,a.length),j=R(0,b.length);let t=(rnd()<.4?a.slice(0,i).concat(b.slice(j)):a).map(e=>rnd()<.04?gene():rnd()<.2?[e[0],e[1],e[2],nudge(e[3],-9,9,3)]:e);if(rnd()<.3)t.splice(R(0,t.length),0,gene());if(t.length>1&&rnd()<.25)t.splice(R(0,t.length-1),1);t=t.filter(e=>e[3]);return t.length?t:[gene()]};
 let soil=warm==='1'?fs.readdirSync(__dirname).filter(x=>/^[svf]_parientas\d+\.json$/.test(x)).flatMap(x=>{const j=JSON.parse(fs.readFileSync(__dirname+'/'+x));return (j.P||j).slice(0,3).map(p=>p.g.genes||p.g)}):[];
 soil=[...new Map(soil.map(g=>[JSON.stringify(g),g])).values()];let c=0;
 for(let round=1;round<=+rounds;round++){const st=[...Array(10)].map((_,i)=>name.charCodeAt(0)*10000+round*100+i),P=[],seen=new Set();
  const one=g=>{const key=JSON.stringify(g);if(seen.has(key))return;seen.add(key);c++;let r=trial(g,st.slice(0,2)),m=note(r);if(P.length<24||m>P[P.length-1].m){r=trial(g,st.slice(2),r);m=note(r);P.push({g,m,r});P.sort((a,b)=>b.m-a.m);if(P.length>24)P.pop()}};
  const t0=Date.now();soil.forEach(one);while(Date.now()-t0<+sec*1000)one(P.length<24||c<150||rnd()<.03?Array.from({length:R(3,14)},gene):child(P[R(0,P.length-1)*rnd()|0].g,P[R(0,P.length-1)].g));
  soil=P.map(p=>p.g);const b=P[0],far=trial(b.g,[...Array(15)].map((_,i)=>900001+i));console.log('linaje',name,'vuelta',round,'semillas',c,`| pasa ${b.r.ok} de ${b.r.n}, nada ${b.r.swim.toFixed(4)} huye ${b.r.flee.toFixed(4)} | nuevos: pasa ${far.ok} de ${far.n}, nada ${far.swim.toFixed(4)} huye ${far.flee.toFixed(4)} | genes ${b.g.length}`);fs.writeFileSync(__dirname+`/a_${name}${round}.json`,JSON.stringify(P))}}
