// the swim is cut into short stretches: the card keeps where each one was and lets the screen have its turn in between.
// One program starts it and another goes on, because the card's compiler chokes on both in one
// node tramos.js PASOS copia|directo folder
const fs=require('fs');const D=__dirname+'/';const PASOS=+process.argv[2]||50,copia=process.argv[3]!=='directo',donde=process.argv[4]||'piso17';
let s=fs.readFileSync(D+'../piso15/nado.cl','utf8');const i=s.indexOf('wide f_nado('),fin=s.indexOf('__kernel void prepara(',i),kj=s.indexOf('__kernel void job(');
const cab=s.slice(0,i),prep=s.slice(fin,kj),f=s.slice(i,fin);const k=f.indexOf('const int n_mlado=81;')+'const int n_mlado=81;'.length,e=f.indexOf('\n v_cuantas=',k);const decl=f.slice(k,e);
const re=/(int|long|wide) ((?:v|n)_\w+)(?:=0)?;/g;const vars=[...decl.matchAll(re)].map(m=>[m[1],m[2]]);if(decl.replace(re,'').trim())throw Error('quedo algo en la declaracion');
let o=0,save='',load='';for(const[c,v]of vars){if(c==='wide'){save+=`EV[${o}]=${v}.s0;EV[${o+1}]=${v}.s1;EV[${o+2}]=${v}.s2;`;load+=`${v}.s0=EV[${o}];${v}.s1=EV[${o+1}];${v}.s2=EV[${o+2}];`;o+=3}else{save+=`EV[${o}]=(ulong)(long)${v};`;load+=`${v}=(${c})EV[${o}];`;o++}}
const M=+f.match(/int m\[(\d+)\]/)[1];const w=f.match(/\n while\((\(v_pasos<v_final\)&&!\*F)\)\{/);if(!w)throw Error('no encuentro el bucle');const a=f.indexOf(w[0]),z=f.indexOf('\n }',a)+3;
let c1=f.slice(0,e).replace('int*F){','int*F,__global int*EM,__global ulong*EV,int*FALTA){');let ida='',vuelta='';if(copia){ida=`for(int i=0;i<${M};i++)EM[i]=m[i];`;vuelta=`for(int i=0;i<${M};i++)m[i]=EM[i];`}else c1=c1.replace(`int m[${M}];`,'__global int*m=EM;');
const guarda=`\n ${save}${ida}*FALTA=1;return wl(0);`;
const f1=c1.replace('f_nado','f_arranca')+f.slice(e,a)+guarda+'\n}\n';
const f2=c1+`\n ${load}${vuelta}\n int turno=0;while(${w[1]}&&turno<${PASOS}){turno++;`+f.slice(a+w[0].length,z)+`\n if(${w[1]}){${guarda}}`+f.slice(z);
const job=(n,g)=>s.slice(kj).replace('void job(',`void ${n}(`).replace('__global const int*jobs,__global int*out){','__global const int*jobs,__global int*out,__global int*em,__global ulong*ev,__global int*falta){').replace('int g=get_global_id(0),F=0,G=0;','int g=get_global_id(0),F=0,G=0,FA=0;'+(g?'if(out[g*6+5]!=2)return;':'')).replace('r=f_nado(','r='+(g?'f_nado(':'f_arranca(')).replace('j[3],&F);',`j[3],&F,em+g*${M},ev+g*${o},&FA);if(FA){out[g*6+5]=2;*falta=1;return;}`);
// sixty four swimmers of a group keep the same place side by side: they read together
const junta=(t,n,g)=>{let r='',p=0;for(;;){const m=new RegExp('(?<![A-Za-z0-9_])'+n+'\\[').exec(t.slice(p));if(!m)return r+t.slice(p);let q=p+m.index+m[0].length,d=1,x=q;while(d){if(t[x]==='[')d++;if(t[x]===']')d--;x++}r+=t.slice(p,p+m.index)+g+'[('+junta(t.slice(q,x-1),n,g)+')*64+LL]';p=x}};
const mezcla=t=>junta(junta(t.replace('__global int*m=EM;','const int LL=get_local_id(0);'),'m','EM'),'EV','EV');
const jj=t=>t.split('em+g*'+M).join('em+(g/64)*'+64*M).split('ev+g*'+o).join('ev+(g/64)*'+64*o);
fs.writeFileSync(D+`../${donde}/nado.cl`,cab+mezcla(f1)+mezcla(f2)+prep+jj(job('arranca',0))+jj(job('sigue',1)));console.log('variables',vars.length,'casillas',o,'tira',M);
