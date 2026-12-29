const fs=require('fs');let s=fs.readFileSync(__dirname+'/siembra_letras.adn','utf8');const ed=(a,b)=>{if(s.split(a).length!==2)throw a;s=s.replace(a,()=>b)};
ed('G ronda H>= 0\n','V "@oye", oye A\nV "@marca", marca A\nV "@codo", codo A\nV "@nariz", nariz A\nZ ronda 1 A\nG ronda H== 1\n');
ed('            Z q 1 A\n            G q H<= hasta\n',`            S i H> 640 C i OJ 5 H== 0 T
                Z v "@g" A
                Z k 1 A
                G k H<= kk
                    S LF hijos ((i JB 1) BO kk BJ k) P 0 T Z v v OB " " OB LF claves (k BO 3 JB 2) OB " " OB LF claves (k BO 3 JB 1) OB " " OB LF claves (k BO 3) OB " " OB LF hijos ((i JB 1) BO kk BJ k) A TAA
                    Z k k BJ 1 A
                TAA
                Z k LF hnini i A
                G k H< LF hnini (i BJ 1)
                    Z v v OB " " OB LF hnue k A
                    Z k k BJ 1 A
                TAA
                V v A
                V "@f", fuerza A
            TAA
            S i H== 1280 T TGA TAA
            Z q hasta BJ 1 A
            G q H<= hasta\n`);
fs.writeFileSync(__dirname+'/ver.adn',s);
