// the three tables side by side in the same places: node mesas.js folder seed base camada
const fs=require('fs'),D=__dirname+'/',[,,o,az,b,r]=process.argv;const P=(s,r)=>fs.readFileSync(D+s+'/pileta.txt','utf8').trim().split(/\r?\n/).map(l=>l.trim().split(/\s+/)).filter(l=>l[0]===r).map(l=>l.slice(5).join(' '));
const A=[P('siembra9','0'),P('siembra9','15'),P('siembra9',r)];const g=fs.readFileSync(D+'jefa29.txt','utf8').trim();if(A.some(a=>a.length!==30))throw Error('mesa incompleta');
let c=fs.readFileSync(D+'siembra9/entero.adn','utf8');const ed=(a,b)=>{if(c.split(a).length!==2)throw Error((c.split(a).length-1)+': '+a);c=c.split(a).join(b)};ed('Z azar 88 A','Z azar '+az+' A');ed('comienzo 380000000 BJ','comienzo '+b+' BJ');
fs.mkdirSync(D+o,{recursive:true});fs.writeFileSync(D+o+'/entero.adn',c);fs.writeFileSync(D+o+'/casa.txt',[g,...A.flat()].join('\n')+'\n');fs.copyFileSync(D+'siembra9/libro.txt',D+o+'/libro.txt');
const S=A.map(a=>new Set(a));console.log('de la mesa del comienzo quedan: camada 30',A[1].filter(x=>S[0].has(x)).length,'| camada '+r+'',A[2].filter(x=>S[0].has(x)).length);
