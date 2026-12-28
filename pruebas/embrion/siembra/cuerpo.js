// a body from its genes, with whole numbers, as the ADN program does it. genes: empuje, sesgo (how twisted), paso (of the twist), vueltas (pushes per minute),
// separa (how far the sisters start), casca (how much of a cell keeps inside), junta (pull between touching cells of the same family)
const fs=require('fs');const {rules,hours,root,nodes,leaves}=require('../reglas.js');const T=Math.trunc;
const seno=g=>{g=(g%360+360)%360;let s=1;if(g>180){g-=180;s=-1}const m=g*(180-g);return T(s*40000*m/(40500-m))};
const HAND={empuje:250,sesgo:500,paso:137,vueltas:1,separa:500,casca:800,junta:0};
function body(G,end=480){let A=2500,B=1500;const rad=[1533];while(rad.length<18)rad.push(T(rad[rad.length-1]*7937/10000));
let c=[{n:root,x:0,y:0,z:0,d:0,b:0}],ord=[c[0]],born=1;const sum=new Map();
for(let t=0;t<=end;t++){let n=c.length;for(let i=0;i<n;i++){const q=c[i],m=q.n;if(m.leaf||hours[m.fam][m.gen]>t)continue;born++;const r=T(rad[q.d]*G.separa/1000);const u=T(r*seno(born*G.paso+90)*G.sesgo/1e8),w=T(r*seno(born*G.paso)*G.sesgo/1e8);let dx=-r,dy=u,dz=w;const ax=rules[m.rule-1][1];if(ax===2){dx=0;dy=r}if(ax===3){dx=0;dz=r}
  const e={n:m.kids[1],x:q.x-dx,y:q.y-dy,z:q.z-dz,d:q.d+1,b:t};q.x+=dx;q.y+=dy;q.z+=dz;q.d++;q.b=t;q.n=m.kids[0];c.push(e);ord.push(e)}
 for(let i=c.length-1;i>=0;i--)if(c[i].n.leaf&&c[i].n.dead&&t-c[i].b>40){const q=c[i];ord.splice(ord.indexOf(q),1);const l=c.pop();if(l!==q)c[i]=l}
 n=c.length;let mx=0;for(const q of c)if(rad[q.d]>mx)mx=rad[q.d];
 for(let v=0;v<G.vueltas;v++){
 for(let k=1;k<n;k++){const e=ord[k];let q=k-1;while(q>=0&&ord[q].x>e.x){ord[q+1]=ord[q];q--}ord[q+1]=e}
 for(let a=0;a<n-1;a++){const p=ord[a],ri=rad[p.d],top=p.x+T((ri+mx)*(G.junta?13:10)/10);for(let b=a+1;b<n;b++){const o=ord[b];if(o.x>top)break;let dx=o.x-p.x,dy=o.y-p.y,dz=o.z-p.z;const s=ri+rad[o.d],m=s*s,q=dx*dx+dy*dy+dz*dz;let k=0;if(q<m&&q>0)k=T((m-q)*G.empuje/(m+q));else if(G.junta&&q*100<m*169&&p.n.fam===o.n.fam)k=-T((q-m)*G.junta/(m+q));if(k){dx=T(dx*k/1000);dy=T(dy*k/1000);dz=T(dz*k/1000);p.x-=dx;p.y-=dy;p.z-=dz;o.x+=dx;o.y+=dy;o.z+=dz}}}
 for(const q of c){const r=T(rad[q.d]*G.casca/1000),a=A-r,b=B-r;let e=T(q.x*q.x*1000/(a*a))+T((q.y*q.y+q.z*q.z)*1000/(b*b));if(e>1000){e+=1000;q.x=T(q.x*2000/e);q.y=T(q.y*2000/e);q.z=T(q.z*2000/e)}}}
 for(const q of c){let s=sum.get(q.n);if(!s)sum.set(q.n,s=[0,0]);s[0]+=q.x;s[1]++}}
return {c,sum}}
const corr=P=>{const m=i=>P.reduce((s,p)=>s+p[i],0)/P.length,a=m(0),b=m(1);let u=0,v=0,w=0;P.forEach(p=>{u+=(p[0]-a)*(p[1]-b);v+=(p[0]-a)**2;w+=(p[1]-b)**2});return u/Math.sqrt(v*w)||0};
const hash=s=>{let h=2166136261;for(const ch of s){h^=ch.charCodeAt(0);h=Math.imul(h,16777619)}h^=h>>>13;h=Math.imul(h,1540483477);return (h^h>>>15)>>>0};
// half of the lineages (from the fourth division on) is for choosing, the other half stays covered
const half=n=>hash('cuerpo'+n.id.replace(/^(AB|MS|E|C|D|P)(.{0,4}).*$/,'$1$2'))&1;
function judge({c,sum}){const r=[0,1].map(h=>{const P=nodes.filter(n=>n.x&&sum.has(n)&&!n.leaf&&half(n)===h).map(n=>[n.x,sum.get(n)[0]/sum.get(n)[1]]);const l=c.filter(q=>q.n.name&&/[LR]$/.test(q.n.name)&&q.n.kind!=='otra'&&half(q.n)===h);return {largo:corr(P),lado:l.filter(q=>(q.y>0)===/L$/.test(q.n.name)).length/l.length,np:P.length,nl:l.length}});return r.map(o=>({...o,nota:(o.largo+2*o.lado-1)/2}))}
module.exports={body,judge,HAND,hash};
if(require.main===module){const t=Date.now();const b=body(HAND);console.log(Date.now()-t,'ms',b.c.length,JSON.stringify(judge(b)))}
