// the two lists together: each cell is a path of a and p from P0; a leaf has a name if some list gives one
const T=require('./arbol.js');const {cell,list,F}=T;
const fold={l:'a',r:'p',d:'a',v:'p'};// only to compare: which of the two sisters
const isP=T.isPath;const div=new Map();// path -> {t,x,y,z, names:[..]}
for(const c of cell.values())div.set(c.id,{t:c.t,x:c.x,y:c.y,z:c.z,kids:c.kids.slice(),missing:!!c.missing});
const emb=list.filter(c=>/^(AB|MS|E|C|D)\.[aplrdv]+$/.test(c.raw||''));const at=new Map();for(const c of emb){if(!at.has(c.path))at.set(c.path,[]);at.get(c.path).push(c)}
let added=[];for(const p of at.keys()){let m=T.motherOf(p);while(m&&!div.has(m)&&!F[m]){added.push(m);div.set(m,{kids:[],fromList:true});m=T.motherOf(m)}}
console.log('divisiones que agrega la lista:',added.join(' '));
const divs=div.size,leaves=divs+1;console.log('divisiones',divs,'=> hojas',leaves);
// the named leaves: names given as daughter + paths of the list whose mother divides
let named=0,unnamed=[];for(const [m,c] of div){const ks=c.kids.filter(k=>!(isP(k)&&(T.motherOf(k)===m)));const pk=c.kids.filter(k=>isP(k)&&T.motherOf(k)===m);const lk=[...at.keys()].filter(p=>T.motherOf(p)===m);
 // each division has two daughters
 const divK=[...div.keys()].filter(k=>T.motherOf(k)===m);const own=2-divK.length;const deadHere=pk.filter(k=>!div.has(k)&&!at.has(k));
 const n=Math.max(0,own-deadHere.length);named+=n;unnamed.push(...deadHere);if(c.kids.length+0<2)console.log('  incompleta',m,c.kids.join(','),'lista:',lk.join(','),'divididas:',divK.join(','))}
console.log('vivas',named,'sin nombre',unnamed.length,'total',named+unnamed.length);
const d=unnamed.filter(k=>at.has(k));console.log('sin nombre pero en la lista',d.length);
module.exports={div,unnamed,at};
