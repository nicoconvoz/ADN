// the crossing by doses: each one mates with the least alike of the whole table, either way round, and takes a few genes of it
const fs=require('fs'),D=__dirname+'/';let c=fs.readFileSync(D+'siembra5/entero.adn','utf8');const ed=(a,b)=>{if(c.split(a).length!==2)throw Error((c.split(a).length-1)+': '+a);c=c.split(a).join(b)};const cut=(a,z,b)=>{const i=c.indexOf(a),j=c.indexOf(z,i);if(i<0||j<0)throw Error('corte '+a);c=c.slice(0,i)+b+c.slice(j)};
ed('    Z sillas FH padres JO kk A\n    Z i 1 A\n',`    Z sillas FH padres JO kk A
    # la pareja de cada una: de toda la mesa, la que menos se le parece. Así se cruzan familias y no hermanas
    FI pareja (sillas) Z 0 A
    Z i 0 A
    G i H< sillas
        Z lejos JB 1 A
        Z q 0 A
        G q H< sillas
            Z v 0 A
            Z j 1 A
            G j H<= kk
                S LF padres (i BO kk BJ j) P LF padres (q BO kk BJ j) T Z v v BJ 1 A TAA
                Z j j BJ 1 A
            TAA
            S v H> lejos T
                Z lejos v A
                FZ pareja (i BJ 1) q A
            TAA
            Z q q BJ 1 A
        TAA
        Z i i BJ 1 A
    TAA
    Z i 1 A
`);
cut('        # la pareja: de cuatro sorteadas','        S i H<= sillas T\n            Z p1 i JB 1 A\n',`        # el hijo es de una y toma una dosis de la otra; la mitad de las veces, al revés
        Z modo 0 A
        Z unode 1 A
        Z rasgo 0 A
        S i H> sillas C i H<= 640 T
            Z azar MI suerte (azar) A
            Z modo azar JO 65536 OJ 4 A
            Z p2 LF pareja (p1 BJ 1) A
            Z azar MI suerte (azar) A
            S azar JO 65536 OJ 2 H== 1 T
                Z q p1 A
                Z p1 p2 A
                Z p2 q A
            TAA
            # de qué tamaño es la dosis: uno de cada ocho a uno de cada ciento veintiocho; si es de un solo rasgo, de todos a uno de cada dieciséis
            Z azar MI suerte (azar) A
            Z k azar JO 65536 OJ 5 A
            Z unode 8 A
            S modo H== 2 T Z unode 1 A TAA
            G k H> 0
                Z unode unode BO 2 A
                Z k k JB 1 A
            TAA
            Z azar MI suerte (azar) A
            Z rasgo azar JO 65536 OJ 9 BJ 1 A
        TAA
`);
cut('        # cuatro maneras de mezclar','        FI filas INT A\n',`        # cuatro maneras de tomar la dosis: gen por gen, por grupo de neuronas, de un solo rasgo, o gen por gen pero sin llegar del todo
        FI cara (600) Z 0 A
        S modo H== 1 T
            Z j 1 A
            G j H<= 600
                Z azar MI suerte (azar) A
                S azar JO 32768 OJ unode H== 0 T FZ cara j 1 A TAA
                Z j j BJ 1 A
            TAA
        TAA
`);
cut('            S modo H== 2 T\n                S LF cara (LF claves (j BO 3) JO 10000','            Z v LF padres (q BO kk BJ j) A\n',`            S clase H== 0 C i H> sillas C modo P 1 T
                S modo P 2 NQ LF claves (j BO 3) JO 10000 OJ 100 H== rasgo T
                    Z azar MI suerte (azar) A
                    S azar JO 32768 OJ unode H== 0 T Z q p2 A TAA
                TAA
            TAA
`);
ed('S modo H== 3 T Z v v BJ (LF padres (p2 BO kk BJ j) JB v) BO tramo JO 8 A TAA','S modo H== 3 C q P p1 T Z v LF padres (p1 BO kk BJ j) BJ (v JB LF padres (p1 BO kk BJ j)) BO tramo JO 8 A TAA');
// the pause follows the one that gives the body
cut('            Z v LF plazos (p2 BJ 1) JO 100 A\n            Z k espera JO 100 A\n','            Z espera v BO 100 BJ espera OJ 100 A\n        TAA\n        S i H> sillas T\n',`            Z v LF plazos (p2 BJ 1) JO 100 A
            Z k espera JO 100 A
            Z azar MI suerte (azar) A
            S azar JO 65536 OJ unode H== 0 T Z v k BJ (v JB k) BO tramo JO 8 A Y Z v k A TAA
`);
ed('Z azar 84 A','Z azar 85 A');ed('comienzo 340000000 BJ','comienzo 350000000 BJ');
fs.mkdirSync(D+'siembra6',{recursive:true});fs.writeFileSync(D+'siembra6/entero.adn',c);console.log('ok');
