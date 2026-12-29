// Draft of the translator: reads functions written in ADN, runs them with integers of any size to learn what each one needs, and writes them for the card
const fs=require('fs');const D=__dirname+'/';
const src=fs.readFileSync(process.env.ADN||D+'gusano.adn','utf8').replace(/#[^\n]*/g,'');
const T=src.match(/"[^"]*"|H==|H<=|H>=|H<|H>|[()]|,|[^\s(),]+/g);
let p=0;const fns={};let site=0;const sites=[];
const eat=x=>{if(T[p]!==x)throw Error(`esperaba ${x}, vino ${T.slice(p-3,p+4).join(' ')}`);p++};
const node=o=>{o.id=site++;sites[o.id]=o;o.max=0n;return o};
function prim(){const t=T[p++];if(t==='('){const e=expr();eat(')');return e}if(t==='JB')return node({k:'neg',a:prim()});if(/^\d+$/.test(t))return{k:'num',v:BigInt(t)};
 if(t==='si'||t==='no')return{k:'bool',v:t==='si'};if(t==='LF'){const l=T[p++];return{k:'at',l,i:prim()}}if(t==='FH')return{k:'len',l:T[p++]};
 if(t==='MI'){const f=T[p++];eat('(');const a=[];while(T[p]!==')'){a.push(expr());if(T[p]===',')p++}p++;return node({k:'call',f,a})}return{k:'var',n:t}}
function term(){let a=prim();while(['BO','JO','OJ'].includes(T[p])){const o=T[p++];a=node({k:o,a,b:prim()})}return a}
function expr(){let a=term();while(['BJ','JB'].includes(T[p])){const o=T[p++];a=node({k:o,a,b:term()})}return a}
function cmp(){const a=expr();if(/^H/.test(T[p])||T[p]==='P'){const o=T[p++];return{k:'cmp',o:{'H==':'==','P':'!=','H<':'<','H>':'>','H<=':'<=','H>=':'>='}[o],a,b:expr()}}return a}
function and(){let a=cmp();while(T[p]==='C'){p++;a={k:'&&',a,b:cmp()}}return a}
function cond(){let a=and();while(T[p]==='NQ'){p++;a={k:'||',a,b:and()}}return a}
function block(ends){const r=[];while(!ends.includes(T[p]))r.push(stmt());return r}
function stmt(){const t=T[p++];
 if(t==='Z'){const n=T[p++];const e=cond();eat('A');return{k:'set',n,e}}
 if(t==='FI'){const n=T[p++];if(T[p]==='INT'){p++;eat('A');return{k:'list',n}}const c=prim();eat('Z');eat('0');eat('A');return{k:'list',n,c}}
 if(t==='FB'){const l=T[p++];const e=expr();eat('A');return{k:'push',l,e}}
 if(t==='FZ'){const l=T[p++];const i=prim();const e=expr();eat('A');return{k:'put',l,i,e}}
 if(t==='TAG'){const e=expr();eat('A');return{k:'ret',e}}
 if(t==='G'){const c=cond();const b=block(['TAA']);p++;return{k:'while',c,b}}
 if(t==='S'){const c=cond();eat('T');const b=block(['TAA','Y']);let e=[];if(T[p++]==='Y'){e=block(['TAA']);p++}return{k:'if',c,b,e}}
 throw Error('no conozco '+T.slice(p-3,p+4).join(' '))}
function fn(name){let i=T.findIndex((t,i)=>t==='M'&&T[i+1]===name);p=i+2;eat('L');const ps=[];while(T[p]!=='A'){const n=T[p++];const l=T[p]==='FI';if(l)p++;eat('INT');if(T[p]===',')p++;ps.push({n,l})}p++;const f={name,ps,V:{},b:null};f.b=block(['M']);fns[name]=f;return f}
const names=['raiz','onda','aprieta','nado'];names.forEach(fn);
// ---- any size: BigInt, with the maximum that each operation and each variable reached
const abs=x=>x<0n?-x:x;const M=(id,x)=>{const s=sites[id];const y=abs(x);if(y>s.max)s.max=y;return x};
function js(e){switch(e.k){case'num':return e.v+'n';case'bool':return String(e.v);case'var':return'v_'+e.n;case'at':return`v_${e.l}[Number(${js(e.i)})-1]`;case'len':return`BigInt(v_${e.l}.length)`;
 case'neg':return`M(${e.id},-${js(e.a)})`;case'call':return`M(${e.id},f_${e.f}(${e.a.map(js).join(',')}))`;case'cmp':case'&&':case'||':return`(${js(e.a)}${e.o||e.k}${js(e.b)})`;
 default:return`M(${e.id},${js(e.a)}${{BJ:'+',JB:'-',BO:'*',JO:'/',OJ:'%'}[e.k]}(${js(e.b)}))`}}
function jss(f,s){switch(s.k){case'set':f.V[s.n]=f.V[s.n]||{max:0n,cap:0,list:false};return`v_${s.n}=W(${JSON.stringify(f.name)},${JSON.stringify(s.n)},${js(s.e)});`;
 case'list':f.V[s.n]={max:0n,cap:0,list:true};return`v_${s.n}=[];`+(s.c?`for(let i=0;i<Number(${js(s.c)});i++)v_${s.n}.push(0n);Q(${JSON.stringify(f.name)},${JSON.stringify(s.n)},v_${s.n}.length);`:'');
 case'push':return`v_${s.l}.push(E(${JSON.stringify(f.name)},${JSON.stringify(s.l)},${js(s.e)}));Q(${JSON.stringify(f.name)},${JSON.stringify(s.l)},v_${s.l}.length);`;
 case'put':return`v_${s.l}[Number(${js(s.i)})-1]=E(${JSON.stringify(f.name)},${JSON.stringify(s.l)},${js(s.e)});`;case'ret':return`return ${js(s.e)};`;
 case'while':return`while(${js(s.c)}){${s.b.map(x=>jss(f,x)).join('')}}`;case'if':return`if(${js(s.c)}){${s.b.map(x=>jss(f,x)).join('')}}else{${s.e.map(x=>jss(f,x)).join('')}}`}}
const E=(f,n,x)=>{const v=fns[f].V[n];const y=abs(x);if(y>v.max)v.max=y;return x};const Q=(f,n,c)=>{const v=fns[f].V[n];if(c>v.cap)v.cap=c};
const W=(f,n,x)=>{const v=fns[f].V[n];if(Array.isArray(x)){v.list=true;Q(f,n,x.length);for(const y of x)E(f,n,y);return x.slice()}if(typeof x==='boolean'){v.bool=true;return x}return E(f,n,x)};
let code='';for(const n of names){const f=fns[n];const b=f.b.map(s=>jss(f,s)).join('');for(const q of f.ps)f.V[q.n]=f.V[q.n]||{max:0n,cap:0,list:q.l,param:true};for(const q of f.ps)f.V[q.n].param=true;
 code+=`function f_${n}(${f.ps.map(q=>'v_'+q.n).join(',')}){${f.ps.filter(q=>!q.l).map(q=>`E('${n}','${q.n}',v_${q.n});`).join('')}let ${Object.keys(f.V).filter(v=>!f.V[v].param).map(v=>'v_'+v).join(',')};${b}}\n`}
const run=new Function('M','W','E','Q',code+'return f_nado')(M,W,E,Q);
const red={};const gus=[];for(const l of fs.readFileSync(D+'red.txt','utf8').trim().split(/\r?\n/)){const a=l.trim().split(/\s+/);if(a[0]==='gusano')gus.push({lazos:BigInt(a[1]),r:a.slice(2).map(BigInt)});else red[a[0]]=a.slice(1).map(BigInt)}
module.exports={fns,names,sites,run,red,gus,M};
if(require.main===module){const ex=fs.readFileSync(D+'exacto.txt','utf8').trim().split(/\r?\n/).map(l=>l.trim().split(/\s+/).map(Number));const yo=fs.readFileSync(D+'yo.txt','utf8').trim(),cs=fs.readFileSync(D+'casa.txt','utf8').trim().split(/\r?\n/).map(x=>x.trim());const g=gus[cs.indexOf(yo)];console.log('gusano',cs.indexOf(yo)+1);
 const t=Date.now();for(const q of [1,2]){const c=900000n+BigInt(q);const u=run(g.r,red.oye,red.moye,red.codo,red.nariz,red.mcodo,red.mlado,g.lazos,c,250n+c*97n%150n);console.log(q,Number(u/10n**26n-5000000n),Number(u%10n**12n/1000000n-500000n),Number(u%1000000n-500000n),'exacto',ex[q-1].join(' '),Date.now()-t,'ms')}
 const bits=x=>x.toString(2).length;const w=sites.filter(s=>bits(s.max)>62);console.log('operaciones',sites.length,'pasan de 62 bits',w.length,'la mas grande',Math.max(...w.map(s=>bits(s.max))),'bits');
 for(const n of names)console.log(n,Object.entries(fns[n].V).map(([k,v])=>k+(v.bool?':b':v.list?`[${v.cap}]:${bits(v.max)}`:':'+bits(v.max))).join(' '))}
