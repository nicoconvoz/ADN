// exam of one worm in several worlds: node probar_mundo.js folder casa starts base 'name:side,thick,lump,flow' ...
const fs=require('fs'),D=__dirname+'/';const [,,d,casa,N,base,...W]=process.argv;let c=require('./mundo.js')(fs.readFileSync(D+'cola3/cola.adn','utf8'));const ed=(a,b)=>{if(c.split(a).length!==2)throw Error((c.split(a).length-1)+': '+a);c=c.split(a).join(b)};
const t='                Z comienzo 720000000',i=c.indexOf('G q H<= 32\n'+t),a=c.lastIndexOf('            Z q 1 A',i),e=c.indexOf('            Z ciega nariz A',i);const call=w=>`MI nado (fuerza, oye, moye, codo, nariz, mcodo, mlado, LF hlazos i OJ 100, comienzo, 250 BJ (comienzo BO 97) OJ 150, LF hlazos i JO 100, ${w})`;
c=c.slice(0,a)+W.map((w,k)=>{const v=w.split(':')[1].split(',').join(', ');return `            Z q 1 A\n            G q H<= ${N}\n                Z comienzo ${base} BJ q A\n                Z visto ${call(v)} A\n                V "@r", ${k+1}, visto A\n                Z q q BJ 1 A\n            TAA\n`}).join('')+'            TGA\n'+c.slice(e);
// any other call keeps calm water
c=c.split('LF hlazos i JO 100) A').join('LF hlazos i JO 100, 14, 100, 0, 0) A');
fs.mkdirSync(D+d,{recursive:true});fs.writeFileSync(D+d+'/cola.adn',c);fs.copyFileSync(D+casa,D+d+'/casa.txt');fs.copyFileSync(D+'cola2/libro.txt',D+d+'/libro.txt');fs.writeFileSync(D+d+'/w.txt',W.join('\n'));
