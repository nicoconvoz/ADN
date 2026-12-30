// of the starts where only one of the two did the four things, how many each took: node pares8.js
const fs=require('fs');const P=d=>{const W=fs.readFileSync(d+'/w.txt','utf8').split('\n'),T=fs.readFileSync(d+'/v.txt','utf8').split(/\r?\n/);return W.map((w,k)=>[w.split(':')[0],T.filter(l=>l.startsWith('@r '+(k+1)+' ')).map(l=>{const q=BigInt(l.split(' ')[2]),B=10000000n;return[q/B**4n,q/B**3n%B,q/B**2n%B,q/B%B,q%B].map(x=>Number(x)-5e6)})])};
let sv=0,sn=0,pv=[0,0],vel=[];for(const s of['a','b']){const v=P('d8v'+s),n=P('d8n'+s);v.forEach(([w,V],i)=>V.forEach((r,j)=>{const x=n[i][1][j],h=Math.max(0,r[1])*.8,g=q=>q[2]>h&&q[3]>h&&q[0]>0&&q[2]>q[1]&&q[3]>0&&q[4]>0,a=g(r),b=g(x);if(a&&!b)sv++;if(b&&!a)sn++}))}
console.log('solo la vieja',sv,'| solo la nueva',sn);
