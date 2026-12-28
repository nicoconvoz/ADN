// cables from genes: every neuron grows one, a stretch after another, and two of them can only be tied where their cables share a place.
// A stretch is how many steps and how much each pull counts. Nothing here knows a name
const {field}=require('./telar.js');const T=Math.trunc;
const PULL=['cabeza','medio','lomo','eje','un lugar','derecho','la punta vecina','las parientas','dar la vuelta'];
const path=n=>{const p=[];for(;n.from;n=n.from)p.unshift(n.from.kids.indexOf(n));return p.reduce((a,b)=>a*2+b,1)};
const kinship=(a,b)=>{let k=0;while(a!==b){if(a>b)a>>=1;else b>>=1;k++}return k};
function ground(c,rnd){const f=field(c,rnd),n=f.n,ns=c.filter(q=>q.n.kind==='neurona');f.kin=new Float32Array(n*n);const p=ns.map(q=>path(q.n));for(let i=0;i<n;i++)for(let j=0;j<n;j++)f.kin[i*n+j]=kinship(p[i],p[j]);f.near=ns.map((_,i)=>ns.map((_,j)=>j).filter(j=>j!==i&&f.kin[i*n+j]<=6));return f}
const A=2500,B=1500,STEP=100;
function grow(f,g){const n=f.n,X=f.N.map(q=>q.x),Y=f.N.map(q=>q.y),Z=f.N.map(q=>q.z),px=new Float64Array(n),py=new Float64Array(n),pz=new Float64Array(n),pts=[];
 const put=()=>pts.push([X.slice(),Y.slice(),Z.slice()]);put();
 for(const t of g.tramos)for(let s=0;s<t.pasos;s++){const w=t.w,x0=X.slice(),y0=Y.slice(),z0=Z.slice(),spot=T(t.lugar*5-2500);
  for(let i=0;i<n;i++){const x=x0[i],y=y0[i],z=z0[i];let dx=0,dy=0,dz=0;const pull=(v,a,b,c)=>{const l=Math.hypot(a,b,c);if(l>STEP/2){dx+=v*a/l;dy+=v*b/l;dz+=v*c/l}};
   if(w[0])dx-=w[0];if(w[1])pull(w[1],0,-y,0);if(w[2])dz+=w[2];if(w[3])pull(w[3],0,-y,-z);if(w[4])pull(w[4],spot-x,0,0);if(w[5]){dx+=w[5]*px[i];dy+=w[5]*py[i];dz+=w[5]*pz[i]}
   if(w[6]){let b=1e18,at=-1;for(let j=0;j<n;j++)if(j!==i){const q=(x0[j]-x)**2+(y0[j]-y)**2+(z0[j]-z)**2;if(q<b&&q>2500){b=q;at=j}}if(at>=0)pull(w[6],x0[at]-x,y0[at]-y,z0[at]-z)}
   if(w[7]&&f.near[i].length){let a=0,b=0,c=0;for(const j of f.near[i]){a+=x0[j];b+=y0[j];c+=z0[j]}const m=f.near[i].length;pull(w[7],a/m-x,b/m-y,c/m-z)}
   if(w[8])pull(w[8],0,-z,y);
   const l=Math.hypot(dx,dy,dz);if(l<1e-6){px[i]=py[i]=pz[i]=0;continue}px[i]=dx/l;py[i]=dy/l;pz[i]=dz/l;let nx=x+STEP*px[i],ny=y+STEP*py[i],nz=z+STEP*pz[i];const e=(nx/A)**2+(ny*ny+nz*nz)/(B*B);if(e>1){const k=1/Math.sqrt(e);nx*=k;ny*=k;nz*=k}X[i]=nx;Y[i]=ny;Z[i]=nz}put()}
 return pts}
function meet(f,pts,size){const n=f.n,box=new Map(),C=new Uint16Array(n*n);for(const [X,Y,Z] of pts)for(let i=0;i<n;i++){const k=(Math.floor((X[i]+4000)/size)*1000+Math.floor((Y[i]+4000)/size))*1000+Math.floor((Z[i]+4000)/size);let b=box.get(k);if(!b)box.set(k,b=new Set());b.add(i)}for(const b of box.values()){const v=[...b];for(let i=0;i<v.length;i++)for(let j=i+1;j<v.length;j++){C[v[i]*n+v[j]]++;C[v[j]*n+v[i]]++}}return C}
function tie(f,g){const n=f.n,C=meet(f,grow(f,g),g.casilla),E=[],M=new Uint8Array(n*n);for(let i=0;i<n;i++){const v=[];for(let j=0;j<n;j++)if(j!==i&&C[i*n+j])v.push([g.kin*f.kin[i*n+j]-g.cruce*C[i*n+j]+f.F[0][i*n+j]/1e6,j]);v.sort((a,b)=>a[0]-b[0]);for(const [,j] of v.slice(0,g.hilos)){const a=Math.min(i,j),b=Math.max(i,j);if(!M[a*n+b]){M[a*n+b]=1;E.push([a,b])}}}return E}
module.exports={PULL,ground,grow,meet,tie,path,kinship};
