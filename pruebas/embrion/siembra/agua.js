// the worm in the water. Seen from its side: a chain of pieces that bend up or down where its own muscles pull. Water this thick for something this small
// has no inertia: at every instant the push of the water adds up to nothing, and from there comes how it moves
const {soil,hears}=require('./herencia.js');const {body}=require('./cuerpo.js');
const S=24,DT=0.02,K=1.4;// pieces, seconds a step, and how much harder the water holds it sideways than lengthways: 1.4, measured on real worms
const WORM={empuje:685,sesgo:78,paso:239,vueltas:4,separa:806,casca:224,junta:18};
function land(){const c=body(WORM).c,f=soil(c,null);f.X=f.N.map(q=>(q.x+2500)/5000);f.Z=f.N.map(q=>q.z/1500);f.Y=f.N.map(q=>q.y/1500);
 f.mus=c.filter(q=>q.n.kind==='musculo').map(q=>({x:(q.x+2500)/5000,z:q.z/1500,y:q.y/1500}));const n=f.n;f.dist=new Float32Array(n*n);for(let i=0;i<n;i++)for(let j=0;j<n;j++)f.dist[i*n+j]=Math.hypot(5*(f.X[i]-f.X[j]),1.5*(f.Y[i]-f.Y[j]),1.5*(f.Z[i]-f.Z[j]))/5;
 // every muscle listens to its three nearest neurons, and pulls the joint it lies on
 f.mus.forEach(m=>{m.near=f.N.map((_,i)=>[Math.hypot(5*(f.X[i]-m.x),1.5*(f.Y[i]-m.y),1.5*(f.Z[i]-m.z)),i]).sort((a,b)=>a[0]-b[0]).slice(0,3).map(e=>e[1]);m.joint=Math.max(0,Math.min(S-2,Math.round(m.x*S-1)))});return f}
// what a neuron is, from what its way left it. Traits:
const TRAIT=['fuerza','siente aca','siente adelante','siente atras','despierta','siente el toque','a los musculos','lenta','a si misma'];
const hear=(f,i,g)=>g[0]===15?(f.Z[i]>0)===!!g[1]:g[0]===16?(f.X[i]<.5)===!!g[1]:hears(f.way[i],g[0],g[1]);
function being(f,genes){return f.way.map((_,i)=>{const t=new Float64Array(TRAIT.length);for(const g of genes)if(hear(f,i,g))t[g[2]]+=g[3]/4;return t})}
// threads go from one neuron to another: [from, to]
function live(f,threads,genes,{time=12,touch=-1,seed=1,film=null,drive=null}={}){const n=f.n,T=being(f,genes),inn=Array.from({length:n},()=>[]);for(const [a,b] of threads)inn[b].push(a);
 const st=new Int32Array(n+1),fr=new Int32Array(threads.length),go=new Float64Array(n);inn.forEach((a,i)=>{st[i+1]=st[i]+a.length;fr.set(a,st[i])});const v=new Float64Array(n),o=new Float64Array(n),mu=new Float64Array(f.mus.length),bend=new Float64Array(S-1),want=new Float64Array(S-1);let s=seed;for(let i=0;i<n;i++){s=(s*1103515245+12345)%2147483648;v[i]=(s/2147483648-.5)*.2}
 const joint=f.X.map(x=>Math.max(0,Math.min(S-2,Math.round(x*S-1)))),tau=T.map(t=>.1+.1*Math.abs(t[7])),norm=inn.map(a=>1/Math.sqrt(a.length||1));let x=0,y=0,a=0;const L=1/S,steps=Math.round(time/DT),track=[];
 const ang=new Float64Array(S),cx=new Float64Array(S),cy=new Float64Array(S),old=new Float64Array(S),ox=new Float64Array(S),oy=new Float64Array(S);
 const shape=(A,X,Y)=>{let t=0,px=0,py=0,mx=0,my=0;for(let k=0;k<S;k++){if(k)t+=bend[k-1];A[k]=t}let m=0;for(let k=0;k<S;k++)m+=A[k]/S;for(let k=0;k<S;k++)A[k]-=m;for(let k=0;k<S;k++){const c=Math.cos(A[k])*L,q=Math.sin(A[k])*L;X[k]=px+c/2;Y[k]=py+q/2;px+=c;py+=q;mx+=X[k]/S;my+=Y[k]/S}for(let k=0;k<S;k++){X[k]-=mx;Y[k]-=my}};
 shape(old,ox,oy);let work=0;
 for(let q=0;q<steps;q++){const t=q*DT,hit=touch>=0&&t>=touch&&t<touch+.5?1:0;for(let i=0;i<n;i++){o[i]=Math.tanh(v[i]);go[i]=T[i][0]*o[i]}
  for(let i=0;i<n;i++){let e=0;for(let k=st[i];k<st[i+1];k++)e+=go[fr[k]];const p=T[i],J=joint[i];e=e*norm[i]+p[4]+p[8]*o[i]+p[1]*bend[J]*3+p[2]*bend[Math.max(0,J-4)]*3+p[3]*bend[Math.min(S-2,J+4)]*3;if(hit&&f.X[i]<.25)e+=4*p[5];v[i]+=DT/tau[i]*(e-v[i])}
  want.fill(0);f.mus.forEach((m,k)=>{let e=0;for(const i of m.near)e+=T[i][6]*o[i];mu[k]+=DT/.1*(Math.max(0,Math.tanh(e))-mu[k]);want[m.joint]+=mu[k]*(m.z>0?1:-1)});
  for(let k=0;k<S-1;k++){const pas=((bend[Math.max(0,k-1)]+bend[Math.min(S-2,k+1)])/2-bend[k]);const nb=Math.max(-.35,Math.min(.35,bend[k]+DT/.15*(.18*Math.max(-2,Math.min(2,want[k]))-bend[k]+pas)));bend[k]=nb}
  if(drive)for(let k=0;k<S-1;k++)bend[k]=drive(k/(S-2),t);
  shape(ang,cx,cy);
  // unknown: how the whole goes (vx, vy, w) so that force and turn add up to zero
  let a11=0,a12=0,a13=0,a22=0,a23=0,a33=0,b1=0,b2=0,b3=0;for(let k=0;k<S;k++){const c=Math.cos(ang[k]),d=Math.sin(ang[k]),ux=(cx[k]-ox[k])/DT,uy=(cy[k]-oy[k])/DT,w=(ang[k]-old[k])/DT;const rxx=K+(1-K)*c*c,rxy=(1-K)*c*d,ryy=K+(1-K)*d*d,X=cx[k],Y=cy[k];const fx=rxx*ux+rxy*uy,fy=rxy*ux+ryy*uy;const tx=-rxx*Y+rxy*X,ty=-rxy*Y+ryy*X;a11+=rxx;a12+=rxy;a22+=ryy;a13+=tx;a23+=ty;a33+=-Y*tx+X*ty+K*L*L/12;b1-=fx;b2-=fy;b3-=-Y*fx+X*fy+K*L*L/12*w}
  const D=a11*(a22*a33-a23*a23)-a12*(a12*a33-a23*a13)+a13*(a12*a23-a22*a13);const vx=(b1*(a22*a33-a23*a23)-a12*(b2*a33-a23*b3)+a13*(b2*a23-a22*b3))/D,vy=(a11*(b2*a33-b3*a23)-b1*(a12*a33-a13*a23)+a13*(a12*b3-b2*a13))/D,w=(a11*(a22*b3-a23*b2)-a12*(a12*b3-b2*a13)+b1*(a12*a23-a22*a13))/D;
  const c=Math.cos(a),d=Math.sin(a);x+=DT*(c*vx-d*vy);y+=DT*(d*vx+c*vy);a+=DT*w;for(let k=0;k<S;k++){old[k]=ang[k];ox[k]=cx[k];oy[k]=cy[k]}
  track.push([x,y,a]);if(film&&q%film.each===0)film.out.push({t,x,y,a,cx:[...cx],cy:[...cy],hit})}
 return track}
const cable=(f,threads)=>threads.reduce((s,[a,b])=>s+f.dist[a*f.n+b],0);
// the moment of the touch changes with every beginning, spread over three seconds, more than one whole beat: touching always at the same instant, they learned that
// instant and not to flee
const TOUCH=seed=>5+3*((seed*0.6180339887498949)%1);
// and the same beginning runs again without the touch: whoever was going back anyway is swaying, not fleeing
// swims: how far it gets towards its head in six seconds, once it has started. flees: how far back it goes in the two seconds after a touch on the nose, or how far ahead without it: the smaller of the two
function judge(f,threads,genes,seeds=[1,2]){let swim=1e9,flee=1e9,ok=0;const ahead=(A,B)=>{const d=[B[0]-A[0],B[1]-A[1]];return -(d[0]*Math.cos(A[2])+d[1]*Math.sin(A[2]))};for(const seed of seeds){const i=t=>Math.round(t/DT)-1,p=live(f,threads,genes,{time:10.6,seed});if(ahead(p[i(3)],p[i(10)])/7<5e-4)return {swim:ahead(p[i(3)],p[i(10)])/7,flee:0,ok:0,n:seeds.length};const at=TOUCH(seed);const h=live(f,threads,genes,{time:at+2.6,seed,touch:at});
  swim=Math.min(swim,ahead(p[i(3)],p[i(10)])/7);const e=Math.min(-ahead(h[i(at+.5)],h[i(at+2.5)]),ahead(p[i(at+.5)],p[i(at+2.5)]))/2;flee=Math.min(flee,e);if(e>0)ok++}return {swim,flee,ok,n:seeds.length}}
module.exports={S,DT,K,TRAIT,land,live,judge,cable,being,hear};
if(require.main===module){const f=land(),n=f.n;// the water by hand, without nerves: a wave from head to tail has to push the worm towards its head
 const genes=[[0,0,0,4],[0,0,6,8],[0,0,2,8]];let t=Date.now();const th=[];for(let i=0;i<n;i++)[...Array(n).keys()].filter(j=>j!==i).sort((a,b)=>f.dist[i*n+a]-f.dist[i*n+b]).slice(0,5).forEach(j=>th.push([j,i]));console.log(judge(f,th,genes),(Date.now()-t)+' ms',th.length,'hilos, cable',cable(f,th).toFixed(1),'largos')}
