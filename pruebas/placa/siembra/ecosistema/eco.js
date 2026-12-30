// the ecosystem: each exam mixes calm water, liquids, thick bands and currents, with a hunter behind each end that swims as the crowned one does
const fs=require('fs'),D=__dirname+'/';let c=require('./mundo.js')(fs.readFileSync(D+'siembra6/entero.adn','utf8'));const CAZA=process.argv[2]||'60',OUT=process.argv[3]||'siembra7';
const ed=(a,b,t=1)=>{if(c.split(a).length!==t+1)throw Error((c.split(a).length-1)+': '+a);c=c.split(a).join(b)};const cut=(a,z,b)=>{const i=c.indexOf(a),j=c.indexOf(z,i);if(i<0||j<0||c.indexOf(a,i+1)>=0)throw Error('corte '+a);c=c.slice(0,i)+b+c.slice(j)};
ed('LF hlazos i JO 100) A','LF hlazos i JO 100, LF lado q, LF espeso q, LF franja q, LF corre q) A',2);
ed('        S etapa H== 2 T Z hasta 32 A TAA\n',`        S etapa H== 2 T Z hasta 32 A TAA
        # el ecosistema (idea de Nicolás): agua mansa, otros líquidos, franjas espesas y corrientes, ocho comienzos de cada uno. La primera criba tiene
        # uno en agua mansa y otro en uno de los demás, por turno
        FI lado INT A
        FI espeso INT A
        FI franja INT A
        FI corre INT A
        Z q 0 A
        G q H< hasta
            Z v q JO 8 A
            S etapa H== 1 T Z v q BO (ronda OJ 3 BJ 1) A TAA
            Z azar MI suerte (azar) A
            Z u azar JO 65536 OJ 4 A
            Z e 1 A
            G u H> 0
                Z e e BO 2 A
                Z u u JB 1 A
            TAA
            Z azar MI suerte (azar) A
            Z u azar JO 32768 OJ 1000 A
            S e H> 4 C v P 2 T Z e 4 A TAA
            S v H== 1 T
                Z azar MI suerte (azar) A
                FB lado 12 BJ azar JO 32768 OJ 29 A
                FB espeso 50 BO e BJ 50 BO e BO u JO 1000 A
            Y
                FB lado 14 A
                FB espeso 100 A
            TAA
            S v H== 2 T FB franja 50 BO e BJ 50 BO e BO u JO 1000 A Y FB franja 0 A TAA
            S v H== 3 T FB corre 5000 BO e BJ 5000 BO e BO u JO 1000 A Y FB corre 0 A TAA
            Z q q BJ 1 A
        TAA
`);
// one way of scoring for both stages
const caza=(n,s)=>`${s}# en cada comienzo, un cazador atrás y otro adelante, tan rápidos como una parte de lo que nada la jefa en ese mismo lugar; al que alcanzan
${s}# no le vale esa mitad. Y cada mitad se compara con lo que hizo el resto ahí mismo: un gel rápido no tapa a un barro lento
${s}FI presa (${n}) Z 0 A
${s}FI medioa (${n}) Z 0 A
${s}FI mediob (${n}) Z 0 A
${s}Z q 1 A
${s}G q H<= ${n}
${s}    Z u ((jefe JB 1) BO ${n} BJ q JB 1) BO 5 BJ 2 A
${s}    S LF nados u H> 0 T FZ presa q LF nados u BO caza JO 100 A TAA
${s}    Z sv 0 A
${s}    Z sm 0 A
${s}    Z j 1 A
${s}    G j H<= FH van
${s}        Z u ((j JB 1) BO ${n} BJ q JB 1) BO 5 A
${s}        Z k MI peor (LF nados (u BJ 1), LF nados (u BJ 3)) A
${s}        S k H> 0 T Z sv sv BJ k A TAA
${s}        Z k MI peor (LF nados (u BJ 4), LF nados (u BJ 5)) A
${s}        S k H> 0 T Z sm sm BJ k A TAA
${s}        Z j j BJ 1 A
${s}    TAA
${s}    FZ medioa q sv JO FH van BJ 1 A
${s}    FZ mediob q sm JO FH van BJ 1 A
${s}    Z q q BJ 1 A
${s}TAA
`;
const vale=(s)=>`${s}Z pa MI peor (LF nados (u BJ 1), LF nados (u BJ 3)) BO 30000 JO LF medioa q A
${s}Z pb MI peor (LF nados (u BJ 4), LF nados (u BJ 5)) BO 30000 JO LF mediob q A
${s}Z k 0 A
${s}S LF nados (u BJ 3) H<= LF presa q NQ pa H< 0 T
${s}    Z pa 0 A
${s}    Z k k BJ 1 A
${s}TAA
${s}S LF nados (u BJ 4) H<= LF presa q NQ pb H< 0 T
${s}    Z pb 0 A
${s}    Z k k BJ 1 A
${s}TAA
${s}Z sa sa BJ pa A
${s}Z sb sb BJ pb A
`;
const four='LF nados (u BJ 1) H> 0 C LF nados (u BJ 3) H> LF nados (u BJ 2) C LF nados (u BJ 4) H> 0 C LF nados (u BJ 5) H> 0';
cut('            FI notas (total) Z 0 A\n','            FI siguen INT A\n',caza('2','            ')+`            FI notas (total) Z 0 A
            Z i 1 A
            G i H<= total
                Z sa 0 A
                Z sb 0 A
                Z doble 0 A
                Z q 1 A
                G q H<= 2
                    Z u ((i JB 1) BO 2 BJ q JB 1) BO 5 A
${vale('                    ')}                    S k H== 0 C ${four} T Z doble doble BJ pa BJ pb A TAA
                    Z q q BJ 1 A
                TAA
                FZ notas i sa BJ sb BJ doble A
                Z i i BJ 1 A
            TAA
`);
cut('    FI pend INT A\n    # la nota suma dos pares','    # la mesa: su nota de este examen',`    FI pend INT A
${caza('32','    ')}    # la nota suma dos pares, y cada par vale lo que su peor mitad: adelante, suelto o si le tocan la cola; atrás, si le tocan la nariz en el agua
    # o contra la pared. Así el que rebota en la pared sin saber nadar no gana nada. Lo que se muestra es lo que hace en agua mansa
    FI ade INT A
    FI atr INT A
    FI da INT A
    FI dc INT A
    FI dm INT A
    FI dp INT A
    # el juez de las cuatro bien: el nado que las tiene, y del que nadie comió, vale doble
    FI bien INT A
    FI mansa INT A
    FI lugares INT A
    FI comida INT A
    FI nota INT A
    Z j 1 A
    G j H<= FH van
        Z sv 0 A
        Z sc 0 A
        Z sm 0 A
        Z sp 0 A
        Z sa 0 A
        Z sb 0 A
        Z st 0 A
        Z tranquila 0 A
        Z donde 0 A
        Z comen 0 A
        Z doble 0 A
        Z q 1 A
        G q H<= 32
            Z u ((j JB 1) BO 32 BJ q JB 1) BO 5 A
            S q H<= 8 T
                Z sv sv BJ LF nados (u BJ 1) BO 4 A
                Z sc sc BJ LF nados (u BJ 3) BO 4 A
                Z sm sm BJ LF nados (u BJ 4) BO 4 A
                Z sp sp BJ LF nados (u BJ 5) BO 4 A
            TAA
            S q OJ 8 H== 1 T Z donde donde BO 10 A TAA
${vale('            ')}            Z comen comen BJ k A
            S k H== 0 C ${four} T
                Z st st BJ 1 A
                S q H<= 8 T Z tranquila tranquila BJ 1 A TAA
                Z donde donde BJ 1 A
                Z doble doble BJ pa BJ pb A
            TAA
            Z q q BJ 1 A
        TAA
        FB da sv A
        FB dc sc A
        FB dm sm A
        FB dp sp A
        FB bien st A
        FB mansa tranquila A
        FB lugares donde A
        FB comida comen A
        FB ade sa A
        FB atr sb A
        FB nota sa BJ sb BJ doble A
        Z j j BJ 1 A
    TAA
    # si a la jefa no la alcanzó ninguno, los cazadores aprenden: uno por ciento más rápidos
    Z cazada LF comida jefe A
    Z cazan caza A
    S cazada H== 0 T Z caza caza BJ 1 A TAA
`);
// the crown keeps the calm water too
ed('FI masbien INT A\n','FI masbien INT A\nFI masmansa INT A\n');for(const t of ['            ','                '])ed('\n'+t+'FB masbien 0 A\n','\n'+t+'FB masbien 0 A\n'+t+'FB masmansa 0 A\n');
ed('            FZ masbien j 0 A\n','            FZ masbien j 0 A\n            FZ masmansa j 0 A\n',2);ed('            FZ masbien sitio 0 A\n','            FZ masbien sitio 0 A\n            FZ masmansa sitio 0 A\n');
ed('            FZ masbien j LF masbien j BJ LF bien j JB LF bien jefe A\n','            FZ masbien j LF masbien j BJ LF bien j JB LF bien jefe A\n            FZ masmansa j LF masmansa j BJ LF mansa j JB LF mansa jefe A\n');
ed('                FZ masbien sitio LF bien j JB LF bien jefe A\n','                FZ masbien sitio LF bien j JB LF bien jefe A\n                FZ masmansa sitio LF mansa j JB LF mansa jefe A\n');
ed('C LF masbien j H>= 0 T','C LF masbien j H>= 0 C LF masmansa j H>= 0 T');ed('ni en las cuatro bien\n','ni en las cuatro bien, ni en las cuatro bien en agua mansa\n');
ed('Z jefe 1 A\n','Z jefe 1 A\nZ caza '+CAZA+' A\n');
const more='"de 32: mansa, liquidos, espesos, corriente", LF lugares jefe, "| la alcanzan", LF comida jefe, "de 64 | cazadores al", cazan, ';
ed('LF bien jefe, "de 32 | le gano','LF bien jefe, '+more+'"| le gano');ed('LF bien jefe, "quieta"','LF bien jefe, '+more+'"| quieta"');
ed('Z azar 85 A','Z azar 86 A');ed('comienzo 350000000 BJ','comienzo 360000000 BJ');
fs.mkdirSync(D+OUT,{recursive:true});fs.writeFileSync(D+OUT+'/entero.adn',c);console.log('ok');
