// the clean tree: P0 to 671 leaves. node = {path (a/p only from P0), id, kids[2], t, x,y,z, name, kind}
const log=console.log;console.log=()=>{};const T=require('./arbol.js');const {at}=require('./arbol2.js');console.log=log;const {cell,list,F}=T;
const named=new Set(list.map(c=>c.path));const NEW={ABalaappppa:1,ABprpppaapa:1,ABalapapapa:1,ABalapppapa:1,ABplpapppp:1,ABprppaaaap:1,ABplpappaa:1,MSappapaa:1,MSapapaa:1,MSppaaaa:1,Eprpp:1};
const DEAD=/^(CEM|tail spike)/;const D=k=>/[aldr v]/.test(k);
function kidsOf(id){const c=cell.get(id);let ks=c?c.kids.slice():[];
 if(!c||!ks.length){if(!NEW[id])return null;ks=[...at.keys()].filter(p=>T.motherOf(p)===id).map(p=>at.get(p)[0].n+'@'+p)}
 return ks}
const isDiv=id=>(cell.has(id)&&cell.get(id).kids.length)||NEW[id];
const S={a:'p',p:'a',l:'r',r:'l',d:'v',v:'d'};const nodes=[];
function build(id,from,letter){const n={id,from,letter,i:nodes.length};nodes.push(n);const c=cell.get(id);n.t=c&&c.t;n.x=c&&c.x;n.y=c&&c.y;n.z=c&&c.z;
 if(!isDiv(id)){n.leaf=true;return n}
 let ks=kidsOf(id);const known=ks.map(k=>k.includes('@')?{name:k.split('@')[0],path:k.split('@')[1]}:T.isPath(k)&&(T.motherOf(k)===id)?{path:k}:{name:k});
 for(const k of known)if(!k.path){const e=[...at.keys()].filter(p=>T.motherOf(p)===id).find(p=>at.get(p).some(q=>q.n===k.name));if(e)k.path=e}
 // the one whose path is not known is the sister of the other; if none is, the order of the file
 const other=p=>p&&S[p.slice(-1)]?p.slice(0,-1)+S[p.slice(-1)]:null;
 if(known.length===1)known.push({path:other(known[0].path)});
 if(!known[0].path&&known[1].path)known[0].path=other(known[1].path);if(!known[1].path&&known[0].path)known[1].path=other(known[0].path);
 if(!known[0].path){known[0].path=id+'a';known[1].path=id+'p';n.guess=true}
 n.kids=known.map(k=>{const special=k.path in F||F[k.path];const l=special?F[k.path][1]:k.path.slice(-1);const m=build(k.path,n,l);if(k.name)m.name=k.name;return m});
 return n}
const root=build('P0',null,'');const leaves=nodes.filter(n=>n.leaf);
for(const n of leaves){n.dead=(!n.name&&!['Z2','Z3'].includes(n.id))||DEAD.test(n.name||'')}
const kind=n=>{if(n.dead)return'muere';const s=n.name||n.id;if(/^mu bod/.test(s))return'musculo';if(/^hyp|^[HPV]\d|^V5L|^V5R|^TL|^TR|^[HVPT][0-9LR]/.test(s))return'piel';if(/^int/.test(s))return'intestino';if(/^(Z2|Z3)/.test(s))return'germinal';
 if(/(so|sh|sh[A-Z]*|so[A-Z]*|sh[1-5][LR]?|so[12]?[LR]?)$/.test(s)&&/(so|sh)/.test(s))return'sosten';if(/^(m\d|mc|pm|e\d|g\d|g1|vpi|M\d|I\d|NSM|MI|MC|arc)/.test(s))return'faringe';if(/^[A-Z]{2,4}\d*[A-Z]*$/.test(s))return'neurona';return'otra'};
for(const n of leaves)n.kind=kind(n);
module.exports={root,nodes,leaves};
if(require.main===module){const c={};leaves.forEach(n=>c[n.kind]=(c[n.kind]||0)+1);log('nudos',nodes.length,'hojas',leaves.length,'mueren',leaves.filter(n=>n.dead).length,'vivas',leaves.filter(n=>!n.dead).length,JSON.stringify(c));
log('hermanas cuyo orden no se sabe',nodes.filter(n=>n.guess).length);log('otras:',leaves.filter(n=>n.kind==='otra').map(n=>n.name).join(' '));log('neuronas:',leaves.filter(n=>n.kind==='neurona').map(n=>n.name).join(' '));
// distinct rules: a subtree is what its two daughters are
const seen=new Map();const key=n=>{if(n.leaf)return n.kind;const ks=n.kids.map(key).sort();const k='('+ks.join(',')+')';seen.set(k,(seen.get(k)||0)+1);return k};key(root);log('divisiones',nodes.filter(n=>!n.leaf).length,'reglas distintas',seen.size,(seen.size/670*100).toFixed(0)+'%');
// against the same tree with its leaves shuffled
const ks0=leaves.map(n=>n.kind);let r=[];let s=7;for(let q=0;q<200;q++){const a=ks0.slice();for(let i=a.length-1;i>0;i--){s=(s*1103515245+12345)%2147483648;const j=Math.floor(s/2147483648*(i+1));[a[i],a[j]]=[a[j],a[i]]}leaves.forEach((n,i)=>n.kind=a[i]);seen.clear();key(root);r.push(seen.size)}leaves.forEach((n,i)=>n.kind=ks0[i]);r.sort((a,b)=>a-b);log('con las hojas barajadas: de',r[0],'a',r[199]);}
