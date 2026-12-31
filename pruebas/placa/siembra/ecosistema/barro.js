// a table that lives only in the mud: half the starts in evenly thick liquid, half in thick bands
const fs=require('fs'),D=__dirname+'/';let c=fs.readFileSync(D+'siembra8/entero.adn','utf8');const ed=(a,b,t=1)=>{if(c.split(a).length!==t+1)throw Error((c.split(a).length-1)+': '+a);c=c.split(a).join(b)};
ed(`        # el ecosistema (idea de Nicolás): agua mansa, otros líquidos, franjas espesas y corrientes, ocho comienzos de cada uno. La primera criba tiene
        # uno en agua mansa y otro en uno de los demás, por turno
`,`        # sólo barro (idea de Nicolás): la mitad de los comienzos en un líquido parejo de una a cuatro veces más espeso que el agua, la otra mitad en
        # franjas espesas. La primera criba tiene uno de cada
`);
ed(`            Z v q JO 8 A
            S etapa H== 1 T Z v q BO (ronda OJ 3 BJ 1) A TAA
`,`            Z v 4 JB q BO 2 JO hasta BO 2 A
`);
ed(`            S e H> 4 C v P 2 T Z e 4 A TAA
            S v H== 1 T
                Z azar MI suerte (azar) A
                FB lado 12 BJ azar JO 32768 OJ 29 A
                FB espeso 50 BO e BJ 50 BO e BO u JO 1000 A
            Y
                FB lado 14 A
                FB espeso 100 A
            TAA
`,`            FB lado 14 A
            S v H== 4 T
                S e H< 2 T Z e 2 A TAA
                S e H> 4 T Z e 4 A TAA
                FB espeso 50 BO e BJ 50 BO e BO u JO 1000 A
            Y
                FB espeso 100 A
            TAA
`);
ed('                S q H<= 8 T Z tranquila tranquila BJ 1 A TAA\n','');
ed('mansa, liquidos, espesos, corriente','parejo, parejo, franjas, franjas',2);
ed('Z azar 87 A','Z azar 88 A');ed('comienzo 370000000 BJ','comienzo 380000000 BJ');
fs.mkdirSync(D+'siembra9',{recursive:true});fs.writeFileSync(D+'siembra9/entero.adn',c);console.log('ok');
