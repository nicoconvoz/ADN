// the whole river again, but the table starts with only two: the best of calm water and the one raised in the mud
const fs=require('fs'),D=__dirname+'/';let c=fs.readFileSync(D+'siembra8/entero.adn','utf8');const ed=(a,b)=>{if(c.split(a).length!==2)throw Error((c.split(a).length-1)+': '+a);c=c.split(a).join(b)};
ed('Z azar 87 A','Z azar 89 A');ed('comienzo 370000000 BJ','comienzo 390000000 BJ');fs.mkdirSync(D+'siembra10',{recursive:true});fs.writeFileSync(D+'siembra10/entero.adn',c);
fs.writeFileSync(D+'siembra10/casa.txt',['cand1.txt','barro62.txt'].map(f=>fs.readFileSync(D+f,'utf8').trim()).join('\n')+'\n');fs.copyFileSync(D+'siembra9fin/libro.txt',D+'siembra10/libro.txt');console.log('ok');
