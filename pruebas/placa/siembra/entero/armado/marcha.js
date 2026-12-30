// reverse is the forward gear woven backwards: the same neurons and muscles, each wire crossed to the other end. the nose is the lever
const fs=require('fs'),D=__dirname+'/';module.exports=c=>{const ed=(a,b)=>{if(c.split(a).length!==2)throw Error((c.split(a).length-1)+': '+a);c=c.replace(a,()=>b)};
ed('lazos INT, comienzo INT, toque INT A\nZ cuantas FH codo A','lazos INT, comienzo INT, toque INT, quieta INT A\nZ cuantas FH codo A');
ed('Z punta 1 A\n','Z punta 1 A\n# la palanca: 1 adelante y -1 atrás. La reversa es la marcha de adelante tejida al revés, con cada cable cruzado a la otra punta. Al cambiar, la\n# mitad que no empuja se queda quieta un rato y después entra (ideas de Nicolás)\nZ marcha 1 A\n');
ed(`        Z ca LF codo ia A
        Z sale 0 A
        Z hasta LF ohasta va A`,`        Z ca LF codo ia A
        S marcha H< 0 T Z ca 24 JB ca A TAA
        Z sale 0 A
        Z hasta LF ohasta va A`);
ed(`        Z ad ca JB 4 A
        S ad H< 1 T Z ad 1 A TAA
        Z at ca BJ 4 A
        S at H> 23 T Z at 23 A TAA
        Z sale sale BO 1000`,`        Z ad ca JB 4 BO marcha A
        S ad H< 1 T Z ad 1 A TAA
        S ad H> 23 T Z ad 23 A TAA
        Z at ca BJ 4 BO marcha A
        S at H< 1 T Z at 1 A TAA
        S at H> 23 T Z at 23 A TAA
        Z sale sale BO 1000`);
ed('        Z k LF mcodo ia A\n        FZ pide k','        Z k LF mcodo ia A\n        S marcha H< 0 T Z k 24 JB k A TAA\n        S tocado C pasos H< toque BJ quieta C (k JB 12) BO punta H> 0 T Z sale 0 A TAA\n        FZ pide k');
ed('        S vez H== 3 T Z punta JB 1 A TAA\n','        S vez H== 3 T Z punta JB 1 A TAA\n        Z marcha JB punta A\n');
return c};
if(require.main===module){let c=module.exports(fs.readFileSync(D+'siembra2/entero.adn','utf8'));const s='250 BJ (comienzo BO 97) OJ 150)';if(c.split(s).length!==3)throw 2;
c=c.split(s).join('250 BJ (comienzo BO 97) OJ 150, LF pausa ((i JB 1) OJ 8 BJ 1))');c=c.replace('G ronda H>= 0\n','FI pausa 0 5 10 15 25 40 75 125 A\nG ronda H>= 0\n');
const t='        Z fija LF ade j BJ LF atr j A\n        S ronda H== 0 T\n';if(c.split(t).length!==2)throw 3;c=c.replace(t,()=>t+'            V "@s", j, LF da j JO 32, LF dc j JO 32, LF dm j JO 32, LF dp j JO 32, LF bien j A\n');
fs.mkdirSync(D+'pausa',{recursive:true});fs.writeFileSync(D+'pausa/pausa.adn',c);
const P=fs.readFileSync(D+'siembra2/pileta.txt','utf8').trim().split(/\r?\n/).map(l=>l.trim()),u=P[P.length-1].split(' ')[0],m=P.filter(l=>l.split(' ')[0]===u).sort((a,b)=>b.split(' ')[1]-a.split(' ')[1]);const casa=[];for(const l of m.slice(0,4))for(let i=0;i<8;i++)casa.push(l.split(/\s+/).slice(5).join(' '));fs.writeFileSync(D+'pausa/casa.txt',casa.join('\n')+'\n');fs.writeFileSync(D+'pausa/libro.txt',fs.readFileSync(D+'siembra2/libro.txt','utf8').split('\n')[0]+'\n');console.log('camada',u,m.slice(0,4).map(l=>l.split(' ').slice(1,5).join('/')).join('  '))}
