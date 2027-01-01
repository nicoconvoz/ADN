// the world written apart, to check the ADN one: node testigo_mundo.js mix brakes gain seed steps
const fs=require('fs'),L=f=>Int32Array.from(fs.readFileSync('datos/'+f+'.txt','utf8').trim().split(/\s+/),Number);const [mix,br,gain,seed,steps]=process.argv.slice(2).map(Number);
const D=L('desde'),W=L('fuerza'),P=L('entrada'),O=L('salida'),H=L('hacia'),N=P.length,M=H.length,q=(x,y)=>Math.trunc(x/y),big=(x,y,z)=>Number(BigInt(x)*BigInt(y)/BigInt(z));let a=seed;const nx=()=>a=(Math.imul(a,1103515245)+12345)&0x7fffffff,r=()=>nx()>>16;
if(mix)for(let k=M;k>1;k--){const hi=r(),u=(hi*32768+r())%k,v=H[k-1];H[k-1]=H[u];H[u]=v}
const In=new Float64Array(N);for(let k=0;k<M;k++)In[H[k]-1]+=W[k];a=seed;const S=new Int8Array(N);for(let i=0;i<N;i++)S[i]=r()%100<br&&P[i]===0?-1:1;
const sq=x=>{if(x>=3e6)return 1e6;const y=q(x,1000);return Number(BigInt(y)*(27000000n+BigInt(y*y))*1000n/(27000000n+9n*BigInt(y*y)))};
const root=n=>{let s=Math.floor(Math.sqrt(n));while(s*s>n)s--;while((s+1)*(s+1)<=n)s++;return s},R=[61,62].map(c=>[...O.keys()].filter(i=>O[i]===c));
// the sine the worm uses, in millionths
const wave=g=>{g-=q(g,6283186)*6283186;if(g>3141593)g-=6283186;if(g<-3141593)g+=6283186;if(g>1570796)g=3141593-g;if(g<-1570796)g=-3141593-g;const s=q(g*g,1e6);let t=1e6-q(s,72);t=1e6-q(s*t,42e6);t=1e6-q(s*t,20e6);t=1e6-q(s*t,6e6);return q(g*t,1e6)},cosine=g=>wave(g+1570796);
const kind=P.map(u=>{const w=q(u,10);return w===1?u%10:[5,6,7,9,11].includes(w)?2+u%10:0});let V=new Float64Array(N),B=new Float64Array(N);const E=new Float64Array(N);
const brain=(el,er,hl,hr)=>{const G=[0,el,er,hl,hr];E.fill(0);for(let i=0;i<N;i++)if(B[i]>0){const h=S[i]*B[i],z=D[i+1]-1;for(let k=D[i]-1;k<z;k++)E[H[k]-1]+=h*W[k]}for(let i=0;i<N;i++){const e=(E[i]?q(E[i]*gain,In[i]*100):0)+G[kind[i]];if(e||V[i]){V[i]+=q(e-V[i],5);B[i]=V[i]>0?sq(V[i]):0}}return R.map(g=>q(g.reduce((x,i)=>x+B[i],0)*1000,g.length))};
const C=[0,0];for(let s=1;s<=200;s++){const m=brain(1e6,1e6,0,0);if(s>175){C[0]+=m[0];C[1]+=m[1]}}const V0=V.slice(),B0=B.slice();console.log('=',mix,seed,q(C[0],25),q(C[1],25));
for(const d of[1,2,3,4,5])for(const c of[3,2,1]){if((d===4&&c>1)||(d===2&&c===3))continue;V=V0.slice();B=B0.slice();a=seed*7919;nx();nx();let x=0,y=0,t=((a>>12)%62832)*100;if(d===2||d===3)t=seed%2?-1570796:1570796;let poles=[],hits=0,stuck=0,brush=0,near=0,path=0,look=0,was=0,wasn=0;
for(let s=1;s<=steps;s++){const co=cosine(t),si=wave(t);if(d===5&&s%75===1){for(let i=0;i<12;){nx();const u=(a>>12)%28000*1000-14e6;nx();const w=(a>>12)%28000*1000-14e6;if((u-x)**2+(w-y)**2>=9e12)poles[i++]=[u,w]}}
let el=1e6,er=1e6,hl=0,hr=0,n=0;if(d===2){el+=si;er-=si}if(d===4)el=er=0;if(d===3){if(si>0)hr=q(si*3,10);else hl=q(-si*3,10)}
if(d!==2&&d!==3){const near1=[];for(const [u,w] of poles){const dx=u-x,dy=w-y,z=dx*dx+dy*dy;if(z<4e12){const l=root(z)||1;near1.push([q(dx*1e6,l),q(dy*1e6,l),l-1e6])}}near1.push([1e6,0,15e6-x],[-1e6,0,15e6+x],[0,1e6,15e6-y],[0,-1e6,15e6+y]);for(const [dx,dy,f] of near1)if(f<1e6){n=1;const g=Math.min(1e6,(1e6-f)*2),l=q(dy*co-dx*si,1e6);hl+=q(g*(1e6-l),2e6);hr+=q(g*(1e6+l),2e6)}}
if(c===2){[el,er]=[er,el];[hl,hr]=[hr,hl]}if(c===3){el=er=1e6;hl=hr=0}let m=brain(el,er,hl,hr).map((v,j)=>big(v,25000000,C[j]));if(m[0]+m[1]>0)t+=q((m[0]-m[1])*125664,m[0]+m[1]);const go=q(root((m[0]+m[1])*500000),5);path+=go;x+=q(go*cosine(t),1e6);y+=q(go*wave(t),1e6);if(d===3)x+=200000;
let p=0;if(d!==2&&d!==3){const e=14500000;if(x>e){x=e;p=1}if(x<-e){x=-e;p=1}if(y>e){y=e;p=1}if(y<-e){y=-e;p=1}for(const [u,w] of poles){const dx=x-u,dy=y-w,z=dx*dx+dy*dy;if(z<2.25e12){const l=root(z)||1;x=u+q(dx*1500000,l);y=w+q(dy*1500000,l);p=1}}}
if(p&&!was)hits++;if(n&&!wasn)brush++;stuck+=p;near+=n;was=p;wasn=n;if(s>steps-50)look+=cosine(t)}console.log('@',mix,seed,d,c,hits,stuck,brush,near,path,x,y,t,q(look,50))}
