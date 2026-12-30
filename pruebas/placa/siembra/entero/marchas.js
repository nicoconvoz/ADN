// the body and the water of the worm, no neurons: which joints wave, and which way the wave runs. 14 sideways for every 10 along, 24 rods
const N=24,l=1/N;const rod=l*l/12*(14-0)/1;
function swim(f,P,cycles=4,sub=200){let X=0,Y=0,R=0,work=0,shape=a=>{let q=0,u=0;const an=[0];for(let k=1;k<N;k++){q+=a[k-1];an.push(q);u+=q}u/=N;let pa=0,pb=0,x=[],y=[],ma=0,mb=0;for(let k=0;k<N;k++){an[k]-=u;const c=Math.cos(an[k])*l,s=Math.sin(an[k])*l;x.push(pa+c/2);y.push(pb+s/2);pa+=c;pb+=s;ma+=x[k];mb+=y[k]}return{an,x:x.map(v=>v-ma/N),y:y.map(v=>v-mb/N)}};
const n=cycles*sub,dt=P/sub;let A=shape(f(0));const h0=A.an;for(let i=1;i<=n;i++){const B=shape(f(i*dt));let M=[[0,0,0],[0,0,0],[0,0,0]],b=[0,0,0],F=[];for(let k=0;k<N;k++){const c=Math.cos(B.an[k]),s=Math.sin(B.an[k]),xx=14-4*c*c,xy=-4*c*s,yy=14-4*s*s,px=B.x[k],py=B.y[k],ux=(px-A.x[k])/dt,uy=(py-A.y[k])/dt,w=(B.an[k]-A.an[k])/dt,rr=14*l*l/12;const tx=xy*px-xx*py,ty=yy*px-xy*py,ex=xx*ux+xy*uy,ey=xy*ux+yy*uy;M[0][0]+=xx;M[0][1]+=xy;M[1][1]+=yy;M[0][2]+=tx;M[1][2]+=ty;M[2][2]+=ty*px-tx*py+rr;b[0]-=ex;b[1]-=ey;b[2]-=ey*px-ex*py+rr*w;F.push([xx,xy,yy,px,py,ux,uy,w,rr])}
const[a,d,e]=M[0],g=M[1][1],h=M[1][2],m=M[2][2],D=a*(g*m-h*h)-d*(d*m-h*e)+e*(d*h-g*e);const s1=(b[0]*(g*m-h*h)-d*(b[1]*m-h*b[2])+e*(b[1]*h-g*b[2]))/D,s2=(a*(b[1]*m-b[2]*h)-b[0]*(d*m-h*e)+e*(d*b[2]-b[1]*e))/D,s3=(a*(g*b[2]-h*b[1])-d*(d*b[2]-b[1]*e)+b[0]*(d*h-g*e))/D;
for(const[xx,xy,yy,px,py,ux,uy,w,rr]of F){const vx=ux+s1-s3*py,vy=uy+s2+s3*px,ww=w+s3;work+=(vx*(xx*vx+xy*vy)+vy*(xy*vx+yy*vy)+rr*ww*ww)*l*dt}
X+=(Math.cos(R)*s1-Math.sin(R)*s2)*dt;Y+=(Math.sin(R)*s1+Math.cos(R)*s2)*dt;R+=s3*dt;A=B}
const T=cycles*P;return{v:-X/T,lat:Y/T,giro:R/T,p:work/T}}
const all=()=>1,cola=k=>k>=12?1:0,cab=k=>k<=12?1:0;const G=20*Math.PI/180;
const wave=(mask,lam,dir,amp)=>t=>Array.from({length:23},(_,i)=>amp*mask(i+1)*Math.sin(2*Math.PI*(t-dir*(i+1)/23/lam)));
console.log('velocidad en largos por ciclo (+ adelante), gasto por ciclo, y avance por gasto; mismo doblez maximo, 20 grados');
for(const lam of[0.5,0.75,1,1.5]){for(const[n,m,d]of[['sola cola, onda hacia atras',cola,1],['sola cabeza, onda hacia atras',cab,1],['sola cabeza, onda hacia adelante',cab,-1],['sola cola, onda hacia adelante',cola,-1],['cuerpo entero, onda hacia atras',all,1],['cuerpo entero, onda hacia adelante',all,-1]]){const r=swim(wave(m,lam,d,G),1);console.log('onda '+lam,n.padEnd(36),'v',r.v.toFixed(4),'gasto',r.p.toFixed(3),'v/gasto',(r.v/r.p).toFixed(4),'v2/gasto',(r.v*r.v/r.p*1000).toFixed(2),'giro',r.giro.toFixed(3))}}
// same energy, not the same bend
console.log('mismo gasto que la cola sola a 20 grados: cuanto avanza el cuerpo entero');
for(const lam of[0.5,0.75,1,1.5]){const c=swim(wave(cola,lam,1,G),1);let a=0,b=G;for(let i=0;i<40;i++){const m=(a+b)/2;swim(wave(all,lam,1,m),1).p>c.p?b=m:a=m}const r=swim(wave(all,lam,1,a),1);console.log('onda',lam,'cola',c.v.toFixed(4),'entero',r.v.toFixed(4),'doblando',(a*57.3).toFixed(1)+' grados')}
