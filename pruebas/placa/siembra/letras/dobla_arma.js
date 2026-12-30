const fs=require('fs'),D=__dirname+'/';let c=fs.readFileSync(D+'../corona.adn','utf8');const ed=(a,b)=>{if(c.split(a).length!==2)throw Error((c.split(a).length-1)+': '+a);c=c.replace(a,()=>b)};
const i=c.indexOf('M nado\n'),j=c.indexOf('# lo que vale un nado:');let n=c.slice(i,j).replace('M nado\n','M nadov\n');const t='    Z pasos pasos BJ 1 A\n    S pasos H== 150 T';if(n.split(t).length!==2)throw 2;n=n.replace(t,()=>'    S vez H== 0 C pasos H>= 150 C pasos H< 500 T V "@d", dobla A TAA\n'+t);c=c.slice(0,j)+n+c.slice(j);
ed('            Z q 1 A\n            G q H<= hasta\n',`            S i H== 1 T
                V "@mcodo", mcodo A
                V "@mlado", mlado A
                V "@codo", codo A
                V "@nariz", nariz A
                V "@moye", moye A
                V "@fuerza", fuerza A
            TAA
            S i H<= 2 T
                Z visto MI nadov (fuerza, oye, moye, codo, nariz, mcodo, mlado, LF hlazos i, 900001, 295) A
                V "@fin", visto A
            Y
                TGA
            TAA
            Z q 1 A\n            G q H<= hasta\n`);fs.writeFileSync(D+'ver.adn',c);
const E=fs.readFileSync(D+'../siembra3/entraron.txt','utf8').trim().split(/\r?\n/).map(l=>l.trim().split(/\s+/)),g=l=>l.slice(5).join(' ');fs.writeFileSync(D+'casa.txt',[E.find(l=>l[2]=='9565'&&l[3]=='28701'),E.find(l=>l[0]=='0'&&l[2]=='9489'),E.find(l=>l[2]=='9530'&&l[3]=='28939')].map(g).join('\n')+'\n');fs.copyFileSync(D+'../siembra3/libro.txt',D+'libro.txt');
