// one tree out of the file: every cell by its path, with the mothers that were missing
const fs=require('fs');const d=__dirname+'/datos/';const rd=f=>fs.readFileSync(d+f,'utf8').replace(/\r/g,'').trim().split('\n').slice(1);
const F={AB:['P0','a'],P1:['P0','p'],EMS:['P1','a'],P2:['P1','p'],MS:['EMS','a'],E:['EMS','p'],C:['P2','a'],P3:['P2','p'],D:['P3','a'],P4:['P3','p'],Z2:['P4','p'],Z3:['P4','a']};
const isPath=s=>/^(AB|MS|E|C|D)[aplrdv]+$/.test(s)||(s in F&&s!=='Z2'&&s!=='Z3')||s==='P0';
const motherOf=s=>s==='P0'?null:F[s]?F[s][0]:s.slice(0,-1);
const rows=rd('nace.csv').map(l=>{const c=l.split(',');return{p:c[0].trim(),x:+c[1],y:+c[2],z:+c[3],a:c[4].trim(),b:c[5].trim(),t:+c[6]}});
const list=rd('lista.tsv').map(l=>l.split('\t')).map(c=>({n:c[0],path:(c[1]||'').replace('.',''),raw:c[1],what:c[2]||''}));
const cell=new Map();const get=n=>{if(!cell.has(n))cell.set(n,{id:n,kids:[]});return cell.get(n)};
for(const r of rows){const m=get(r.p);if(m.t!==undefined){if(!m.x&&r.x){m.x=r.x;m.y=r.y;m.z=r.z}else if(r.x&&m.x){m.x=(m.x+r.x)/2;m.y=(m.y+r.y)/2;m.z=(m.z+r.z)/2}continue}
 m.t=r.t;if(r.x){m.x=r.x;m.y=r.y;m.z=r.z}m.kids=[r.a,r.b]}
for(const c of [...cell.values()])if(c.id!=='P0'){const p=motherOf(c.id);if(!cell.has(p)||cell.get(p).t===undefined){const m=get(p);m.missing=1;if(!m.kids.includes(c.id))m.kids.push(c.id)}}
// the leaves
let leaves=[],nodes=0;const walk=(id,from,depth)=>{nodes++;const real=isPath(id)&&!(F[id]&&F[id][0]!==from&&from);const c=real?cell.get(id):null;if(c&&c.kids.length){for(const k of c.kids)walk(k,id,depth+1)}else leaves.push({id,from,depth})};walk('P0',null,0);
module.exports={cell,leaves,list,rows,motherOf,isPath,F,rd};
if(require.main===module){const dead=leaves.filter(l=>isPath(l.id)&&!(l.id in F));
console.log('nudos',nodes,'hojas',leaves.length,'| con nombre propio',leaves.length-dead.length,'| que nunca recibieron nombre',dead.length,'| madres que faltaban',[...cell.values()].filter(c=>c.missing).length);
console.log('madres con una sola hija',[...cell.values()].filter(c=>c.kids.length===1).map(c=>c.id+'>'+c.kids).join(' '));
console.log('sin nombre:',dead.map(l=>l.id).join(' ').slice(0,700));
const reach=new Set();const w=(id)=>{const c=cell.get(id);if(!c||reach.has(id))return;reach.add(id);c.kids.forEach(k=>{if(isPath(k)&&motherOf(k)===id)w(k)})};w('P0');console.log('divididas alcanzables',reach.size,'de',cell.size,[...cell.keys()].filter(k=>!reach.has(k)).join(' '));}
