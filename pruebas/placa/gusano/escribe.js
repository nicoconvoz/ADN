const fs=require('fs');const D=__dirname+'/';const{fns,names,sites,run,red,gus}=require('./traduce.js');
// what each one needs is learned with a few works; if another needs more, the card says so
for(const[g,q]of[[5,1],[0,2],[15,3]]){const c=900000n+BigInt(q);run(gus[g].r,red.oye,red.moye,red.codo,red.nariz,red.mcodo,red.mlado,gus[g].lazos,c,250n+c*97n%150n)}
const bits=x=>x.toString(2).length;const cl=m=>{const b=m===0n?0:bits(m);return b<=29?0:b<=61?1:2};const CT=['int','long','wide'];
const conv=(s,a,b)=>a===b?s:a<b?(b===1?`(long)(${s})`:`wl(${s})`):b===1?`wtl(${s},F)`:a===1?`li(${s},F)`:`li(wtl(${s},F),F)`;
let f;const vc=n=>cl(f.V[n].max);
function ex(e){switch(e.k){case'num':{const c=cl(e.v);return{c,s:c?e.v+'L':String(e.v)}}case'bool':return{b:1,s:e.v?'1':'0'};
 case'var':return f.V[e.n].bool?{b:1,s:'v_'+e.n}:{c:vc(e.n),s:'v_'+e.n};case'at':{const i=ex(e.i);return{c:f.V[e.l].param?0:vc(e.l),s:`v_${e.l}[${conv(i.s,i.c,0)}-1]`}}
 case'len':return{c:0,s:'n_'+e.l};case'neg':{const a=ex(e.a);const c=Math.max(a.c,cl(e.max));const x=conv(a.s,a.c,c);return{c,s:c===2?`nw(${x})`:`(-${x})`}}
 case'call':{const g=fns[e.f];const s=`f_${e.f}(${e.a.map((a,i)=>{const x=ex(a);return conv(x.s,x.c,cl(g.V[g.ps[i].n].max))}).join(',')},F)`;return{c:g.rc,s}}
 case'&&':case'||':return{b:1,s:`(${ex(e.a).s}${e.k}${ex(e.b).s})`};
 case'cmp':{const a=ex(e.a),b=ex(e.b);if(a.b||b.b)return{b:1,s:`(${a.s}${e.o}${b.s})`};const c=Math.max(a.c,b.c);const x=conv(a.s,a.c,c),y=conv(b.s,b.c,c);return{b:1,s:c===2?`(cw(${x},${y})${e.o}0)`:`(${x}${e.o}${y})`}}
 default:{const a=ex(e.a),b=ex(e.b),r=cl(e.max);const c=Math.max(a.c,b.c,r);
  if(e.k==='BO'&&c===1&&a.c===0&&b.c===0)return{c:1,s:`mil(${a.s},${b.s})`};if(e.k==='BO'&&c===2&&a.c<2&&b.c<2)return{c:2,s:`mll(${a.s},${b.s})`};
  const x=conv(a.s,a.c,c),y=conv(b.s,b.c,c);let s;const L='ilw'[c];
  if(e.k==='JO')s=c===2?`qw(${x},${y},F,0)`:`d${L}(${x},${y},F)`;else if(e.k==='OJ')s=c===2?`qw(${x},${y},F,1)`:`r${L}(${x},${y},F)`;else s=`${{BJ:'a',JB:'s',BO:'m'}[e.k]}${L}(${x},${y},F)`;
  return r<c&&(e.k==='JO'||e.k==='OJ'||e.k==='JB'||e.k==='BJ')?{c:r,s:conv(s,c,r)}:{c,s}}}}
function st(s,t){const N='\n'+t;switch(s.k){
 case'set':{const v=f.V[s.n];if(v.list){const o=s.e.n;return`${N}for(int i=0;i<n_${o};i++)v_${s.n}[i]=${conv(`v_${o}[i]`,vc(o),vc(s.n))};n_${s.n}=n_${o};`}const e=ex(s.e);return`${N}v_${s.n}=${v.bool?e.s:conv(e.s,e.c,vc(s.n))};`}
 case'list':if(!s.c)return`${N}n_${s.n}=0;`;{const c=ex(s.c);return`${N}n_${s.n}=${c.s};if(n_${s.n}>${f.V[s.n].cap}){*F=1;n_${s.n}=${f.V[s.n].cap};}for(int i=0;i<n_${s.n};i++)v_${s.n}[i]=0;`}
 case'push':{const e=ex(s.e);return`${N}if(n_${s.l}<${f.V[s.l].cap})v_${s.l}[n_${s.l}++]=${conv(e.s,e.c,vc(s.l))};else *F=1;`}
 case'put':{const i=ex(s.i),e=ex(s.e);return`${N}v_${s.l}[${conv(i.s,i.c,0)}-1]=${conv(e.s,e.c,vc(s.l))};`}
 case'ret':{const e=ex(s.e);return`${N}return ${conv(e.s,e.c,f.rc)};`}
 case'while':return`${N}while(${ex(s.c).s}&&!*F){${s.b.map(x=>st(x,t+' ')).join('')}${N}}`;case'if':return`${N}if(${ex(s.c).s}){${s.b.map(x=>st(x,t+' ')).join('')}${N}}`+(s.e.length?`else{${s.e.map(x=>st(x,t+' ')).join('')}${N}}`:'')}}
let o=fs.readFileSync(D+'ancho.cl','utf8');
const rets=(b,r=[])=>{for(const s of b){if(s.k==='ret')r.push(s.e);if(s.b)rets(s.b,r);if(s.e&&Array.isArray(s.e))rets(s.e,r)}return r};
for(const n of names){f=fns[n];f.rc=0;f.rc=Math.max(...rets(f.b).map(e=>ex(e).c));
 const ps=f.ps.map(q=>q.l?`__global const int*v_${q.n}`:`${CT[vc(q.n)]} v_${q.n}`);const ls=Object.entries(f.V).filter(([k,v])=>!v.param);
 const lens=f.ps.filter(q=>q.l).map(q=>`const int n_${q.n}=${q.n==='rasgo'?gus[0].r.length:red[q.n].length};`).join('');
 o+=`${CT[f.rc]} f_${n}(${ps.join(',')},int*F){${lens}\n${ls.map(([k,v])=>v.list?` ${CT[cl(v.max)]} v_${k}[${v.cap||1}];int n_${k}=0;`:` ${v.bool?'int':CT[cl(v.max)]} v_${k}${!v.bool&&cl(v.max)===2?'':'=0'};`).join('')}${f.b.map(s=>st(s,' ')).join('')}\n}\n`}
f=fns.nado;const L=['oye','moye','codo','nariz','mcodo','mlado'];
o+=`__kernel void job(${L.map(x=>`__global const int*${x}`).join(',')},__global const int*rasgos,__global const int*jobs,__global ulong*out){
 int g=get_global_id(0),F=0;__global const int*j=jobs+g*4;wide r=${f.rc===2?'':'wl'}(f_nado(rasgos+j[0]*${gus[0].r.length},${L.join(',')},j[1],j[2],j[3],&F));
 out[g*4]=r.s0;out[g*4+1]=r.s1;out[g*4+2]=r.s2;out[g*4+3]=F;}
`;
fs.writeFileSync(D+'nado.cl',o);const bin=(n,a)=>{const b=Buffer.alloc(a.length*4);a.forEach((x,i)=>b.writeInt32LE(Number(x),i*4));fs.writeFileSync(D+n,b)};
L.forEach((x,i)=>bin(`b${i}.bin`,red[x]));bin('b6.bin',gus.flatMap(g=>g.r));const J=[];const cuantos=+process.argv[2]||64;for(let k=0;k<cuantos;k++){const g=(5+Math.floor(k/32))%gus.length,c=900001+k%32;J.push(g,Number(gus[g].lazos),c,250+c*97%150)}bin('b7.bin',J);console.log('programa',o.length,'letras, trabajos',cuantos);
