// the two families crossed: the mate is the least alike of four drawn, and what works together travels together
const fs=require('fs'),D=__dirname+'/';let c=fs.readFileSync(D+'siembra4/entero.adn','utf8');const ed=(a,b,n=1)=>{if(c.split(a).length!==n+1)throw Error((c.split(a).length-1)+': '+a);c=c.split(a).join(b)};
ed('        S i H<= sillas T\n            Z p1 i JB 1 A\n',`        # la pareja: de cuatro sorteadas, la que menos se le parece. Así se cruzan familias y no hermanas
        Z modo 0 A
        S i H> sillas C i H<= 640 T
            Z azar MI suerte (azar) A
            Z modo azar JO 65536 OJ 4 A
            Z lejos JB 1 A
            Z e 0 A
            G e H< 4
                Z azar MI suerte (azar) A
                Z q azar JO 32768 OJ (FH padres JO kk) A
                Z v 0 A
                Z j 1 A
                G j H<= kk
                    S LF padres (p1 BO kk BJ j) P LF padres (q BO kk BJ j) T Z v v BJ 1 A TAA
                    Z j j BJ 1 A
                TAA
                S v H> lejos T
                    Z lejos v A
                    Z p2 q A
                TAA
                Z e e BJ 1 A
            TAA
        TAA
        S i H<= sillas T
            Z p1 i JB 1 A
`);
ed('        Z espera LF plazos (p1 BJ 1) A\n        S i H> sillas T\n',`        Z espera LF plazos (p1 BJ 1) A
        # qué parte de la distancia entre los dos camina el hijo, en octavos
        Z azar MI suerte (azar) A
        Z tramo azar JO 65536 OJ 7 BJ 1 A
        S i H> sillas C i H<= 640 T
            Z v LF plazos (p2 BJ 1) JO 100 A
            Z k espera JO 100 A
            S modo H== 3 T Z v k BJ (v JB k) BO tramo JO 8 A Y
                Z azar MI suerte (azar) A
                S azar JO 65536 OJ 2 H== 0 T Z v k A TAA
            TAA
            Z espera v BO 100 BJ espera OJ 100 A
        TAA
        S i H> sillas T
`);
ed('i H> 214 T Z clase 3','i H> 640 T Z clase 3');ed('i H> 427 C','i H> 800 C');ed('i H> 640 T Z clase 200','i H> 960 T Z clase 200');
ed('S i H> 800 T Z veces 3','S i H> 1040 T Z veces 3');ed('S i H> 960 T Z veces 5','S i H> 1120 T Z veces 5');ed('S i H> 1120 T Z veces 10','S i H> 1200 T Z veces 10');
ed('        FI filas INT A\n        Z j 1 A\n        G j H<= kk\n            Z q p1 A\n            S clase H== 0 T\n',`        # cuatro maneras de mezclar: gen por gen, por grupo de neuronas, por rasgo, o a mitad de camino entre los dos
        FI cara (600) Z 0 A
        S modo H== 1 NQ modo H== 2 T
            Z j 1 A
            G j H<= 600
                Z azar MI suerte (azar) A
                FZ cara j azar JO 65536 OJ 2 A
                Z j j BJ 1 A
            TAA
        TAA
        FI filas INT A
        Z j 1 A
        G j H<= kk
            Z q p1 A
            S modo H== 1 T
                S LF cara (LF claves (j BO 3 JB 2) BO 2 BJ LF claves (j BO 3 JB 1) BJ 1) H== 1 T Z q p2 A TAA
            TAA
            S modo H== 2 T
                S LF cara (LF claves (j BO 3) JO 10000 OJ 100 BJ 1) H== 1 T Z q p2 A TAA
            TAA
            S clase H== 0 C modo H== 0 T
`);
ed('            FB filas LF padres (q BO kk BJ j) A\n',`            Z v LF padres (q BO kk BJ j) A
            S modo H== 3 T Z v v BJ (LF padres (p2 BO kk BJ j) JB v) BO tramo JO 8 A TAA
            FB filas v A
`);
ed('        FB hclase clase A\n','        FB hclase clase A\n        S clase H== 0 T FB hmodo modo BJ 1 A Y FB hmodo 0 A TAA\n');
ed('    Z hclase LF hclase (1, 0) A\n','    Z hclase LF hclase (1, 0) A\n    Z hmodo LF hmodo (1, 0) A\n');ed('FI hclase INT A\n','FI hclase INT A\nFI hmodo INT A\n');
ed('            FZ plazos sitio LF hlazos i A\n','            FB "modos.txt" ronda OB " " OB LF hmodo i OB " " OB LF hclase i OB " " OB fija JO 32 OB " " OB LF da j JO 32 OB " " OB LF dm j JO 32 OB " " OB LF dp j JO 32 A\n            FZ plazos sitio LF hlazos i A\n');
ed('                FB masbien 0 A\n                FB masnota 0 A\n            TAA\n','                FB masbien 0 A\n                FB masnota 0 A\n                # la silla nueva trae su lugar para los genes y para la pausa\n                FB plazos 0 A\n                Z k 1 A\n                G k H<= kk\n                    FB padres 0 A\n                    Z k k BJ 1 A\n                TAA\n            TAA\n');
ed('Z azar 83 A','Z azar 84 A');ed('comienzo 330000000 BJ','comienzo 340000000 BJ');
fs.mkdirSync(D+'siembra5',{recursive:true});fs.writeFileSync(D+'siembra5/entero.adn',c);console.log('ok');
