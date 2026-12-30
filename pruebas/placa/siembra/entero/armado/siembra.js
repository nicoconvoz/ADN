// the whole worm: S body, a nose at each end, and a new exam every round that the whole table takes
const fs=require('fs'),D=__dirname+'/';let c=fs.readFileSync(D+'../corona.adn','utf8');const ed=(a,b)=>{if(c.split(a).length!==2)throw Error((c.split(a).length-1)+': '+a);c=c.replace(a,()=>b)};const cut=(a,b,t)=>{const i=c.indexOf(a),j=c.indexOf(b,i);if(i<0||j<0)throw Error('cut '+a+' | '+b);c=c.slice(0,i)+t+c.slice(j)};
c=require('./cuerpo.js')(c,{cable:1,siente:1,ese:1});
ed('# los músculos'.length?'Z ia 1 A\nG ia H<= FH musc\n    Z i LF musc ia A\n    Z q 0 A\n':'','# el cuerpo entero (ideas de Nicolás): los músculos se reparten de la cabeza a la cola con su cable puesto, cada neurona siente el lugar\n# adonde fueron los suyos, y la mitad de adelante tira para el otro lado: así el cuerpo hace una S y no se enrosca\nZ ia 1 A\nG ia H<= FH musc\n    Z i LF musc ia A\n    Z q 0 A\n');
// two noses: along the family tree, one sister feels the front and the next one the tail
ed('# cada renglón de la casa es un gusano',`# dos narices: las neuronas que sienten el toque se toman por parentesco, y una de cada dos teje su cable hasta la cola (idea de Nicolás)
FI linaje INT A
Z ia 1 A
G ia H<= FH neu
    Z va LF camino (LF neu ia) A
    G va H< 1048576
        Z va va BO 2 A
    TAA
    FB linaje va BO 1000 BJ ia A
    Z ia ia BJ 1 A
TAA
FI teje INT A
Z ia 1 A
G ia H<= FH neu
    Z q 0 A
    Z ja 1 A
    G ja H<= FH neu
        S LF nariz ja H== 1 C LF linaje ja H< LF linaje ia T Z q q BJ 1 A TAA
        Z ja ja BJ 1 A
    TAA
    Z k LF nariz ia A
    S k H== 1 C q OJ 2 H== 1 T Z k JB 1 A TAA
    FB teje k A
    Z ia ia BJ 1 A
TAA
Z nariz teje A
# cada renglón de la casa es un gusano`);
// the swim: a fourth time, touched on the tail
cut('# un gusano nada desde un comienzo;','M nado\n',`# un gusano nada desde un comienzo; al tocarlo se copia y sigue por cuatro lados: suelto, tocado adelante en el agua, tocado adelante contra la
# pared y tocado atrás. Devuelve en un solo número, en millonésimas de su largo por segundo: cuánto avanza, cuánto avanza suelto desde el toque,
# cuánto avanza si le tocan la cola, y cuánto retrocede si le tocan la nariz, en el agua y contra la pared
`);
ed('S firmes H== 0 T TAG ((5000000 BO 10000000 BJ 5000000) BO 10000000 BJ 5000000) BO 1000000000000 A TAA','S firmes H== 0 T TAG (((5000000 BO 10000000 BJ 5000000) BO 10000000 BJ 5000000) BO 10000000 BJ 5000000) BO 10000000 BJ 5000000 A TAA');
ed('Z apurado 0 A\nG pasos H< final','Z apurado 0 A\nZ empujon 0 A\nZ punta 1 A\nG pasos H< final');
ed('LF nariz ia H== 1 T Z sale','LF nariz ia H== punta T Z sale');
ed('        S vez H== 2 T Z apurado JB q A TAA\n','        S vez H== 2 T Z apurado JB q A TAA\n        S vez H== 3 T Z empujon JB q A TAA\n');
ed('    S vez H== 1 C pasos H== toque BJ 125 T Z otravez si A TAA','    S (vez H== 1 NQ vez H== 2) C pasos H== toque BJ 125 T Z otravez si A TAA');
ed('        Z vez vez BJ 1 A\n','        Z vez vez BJ 1 A\n        S vez H== 3 T Z punta JB 1 A TAA\n');
cut('S tocado H== no T Z apurado suelto A TAA','M principal\n',`TAG (((((nadado BJ 5000000) BO 10000000 BJ suelto BJ 5000000) BO 10000000 BJ empujon BJ 5000000) BO 10000000 BJ musculo BJ 5000000) BO 10000000 BJ (JB apurado) BJ 5000000) A

`);
// the table
ed('Z quietos 4 A\nZ caben 20 A','Z caben 30 A');ed('Z piso 30000 BO 32 A\n','# en cuántos exámenes seguidos le ganó a la jefa, y por cuánto hacia adelante y hacia atrás\nFI gano INT A\nFI masade INT A\nFI masatr INT A\n');
ed('Z record JB 1 A\n','');ed('Z azar 70 A','Z azar '+(+process.argv[2]||80)+' A');
cut('    # la que desafía a la jefa','    Z i 1 A\n    G i H<= total\n        # la uno','    # las primeras son la mesa entera, tal cual: todas rinden el mismo examen, y cada camada es uno nuevo\n    Z sillas FH padres JO kk A\n');
ed('        # la uno es siempre el jefe y la dos la de mejor nota: rinden juntas el examen de la corona\n','');
cut('        S ronda H== 0 T Z p1 i JB 1 A TAA','        FB hlazos',`        S i H<= sillas T
            Z p1 i JB 1 A
            Z p2 p1 A
            Z p3 p1 A
            Z p4 p1 A
        TAA
`);
ed('    # primero todas desde dos comienzos nuevos; después las mejores van a la final, con los 32 de siempre y 16 nuevos','    # primero todas desde dos comienzos nuevos; después la mesa y las 43 mejores crías, desde otros 32 que tampoco vio nadie');
ed('T Z hasta 48 A TAA','T Z hasta 32 A TAA');
cut('                Z comienzo 900000 BJ q A','                Z j (w JB 1)','                Z comienzo '+(+process.argv[3]||300000000)+' BJ ronda BO 50 BJ (etapa JB 1) BO 2 BJ q A\n');
cut('            FB nados u JO 1000','            Z w w BJ 1 A',`            FB nados u JO 10000000000000000000000000000 JB 5000000 A
            FB nados u JO 1000000000000000000000 OJ 10000000 JB 5000000 A
            FB nados u JO 100000000000000 OJ 10000000 JB 5000000 A
            FB nados u JO 10000000 OJ 10000000 JB 5000000 A
            FB nados u OJ 10000000 JB 5000000 A
`);
cut('                    Z v JB LF nados (u BJ 3) A\n','                    Z q q BJ 1 A','                    FZ notas i LF notas i BJ LF nados (u BJ 1) BJ LF nados (u BJ 3) BJ LF nados (u BJ 4) BJ LF nados (u BJ 5) A\n');
cut('            FB siguen 2 A','            Z van siguen A',`            FI usada (total) Z 0 A
            Z siguen LF siguen (1, 0) A
            Z i 1 A
            G i H<= sillas
                FB siguen i A
                FZ usada i 1 A
                Z i i BJ 1 A
            TAA
            G FH siguen H< sillas BJ 43
                Z elegido 0 A
                Z i 1 A
                G i H<= total
                    S LF usada i H== 0 T
                        S elegido H== 0 T Z elegido i A Y S LF notas i H> LF notas elegido T Z elegido i A TAA TAA
                    TAA
                    Z i i BJ 1 A
                TAA
                FZ usada elegido 1 A
                FB siguen elegido A
            TAA
`);
const g0=c.indexOf('            # sus genes por escrito'),g1=c.indexOf('            S sitio H> FH fijas T',g0);const genes=c.slice(g0,g1);
const escribe=(j,ind)=>`Z letras "" A
Z k 1 A
G k H<= kk
    Z u LF padres ((${j} JB 1) BO kk BJ k) A
    Z que LF claves (k BO 3) A
    S u P 0 C que H> 9 T Z letras letras OB " [" OB LF claves (k BO 3 JB 2) OB "." OB LF claves (k BO 3 JB 1) OB " " OB LF sentido (que JO 10000 OJ 100 BJ 1) OB ": " OB LF sentido (que JO 100 OJ 100 BJ 1) OB " " OB LF nombre (que JO 1000000) OB " " OB LF sentido (que OJ 100 BJ 1) OB " x" OB u OB "]" A TAA
    Z k k BJ 1 A
TAA
`.split('\n').map(l=>l?ind+l:l).join('\n');
cut('    FI pend INT A\n','    # las letras nuevas de los que se quedaron',`    FI pend INT A
    # la nota suma lo que hace bien en las cuatro: adelante si está suelto o le tocan la cola, atrás si le tocan la nariz
    FI da INT A
    FI dc INT A
    FI dm INT A
    FI dp INT A
    FI bien INT A
    Z j 1 A
    G j H<= FH van
        Z sv 0 A
        Z sc 0 A
        Z sm 0 A
        Z sp 0 A
        Z st 0 A
        Z q 1 A
        G q H<= 32
            Z u ((j JB 1) BO 32 BJ q JB 1) BO 5 A
            Z sv sv BJ LF nados (u BJ 1) A
            Z sc sc BJ LF nados (u BJ 3) A
            Z sm sm BJ LF nados (u BJ 4) A
            Z sp sp BJ LF nados (u BJ 5) A
            S LF nados (u BJ 1) H> 0 C LF nados (u BJ 3) H> LF nados (u BJ 2) C LF nados (u BJ 4) H> 0 C LF nados (u BJ 5) H> 0 T Z st st BJ 1 A TAA
            Z q q BJ 1 A
        TAA
        FB da sv A
        FB dc sc A
        FB dm sm A
        FB dp sp A
        FB bien st A
        Z j j BJ 1 A
    TAA
    S ronda H== 0 T
        Z j 2 A
        G j H<= sillas
            S LF da j BJ LF dc j BJ LF dm j BJ LF dp j H> LF da jefe BJ LF dc jefe BJ LF dm jefe BJ LF dp jefe T Z jefe j A TAA
            Z j j BJ 1 A
        TAA
    TAA
    # la mesa: su nota de este examen, y si le ganó a la jefa
    Z j 1 A
    G j H<= sillas
        Z fija LF da j BJ LF dc j BJ LF dm j BJ LF dp j A
        S ronda H== 0 T
            FB fijas fija A
            FB fv 0 A
            FB fm 0 A
            FB fp 0 A
            FB camada 0 A
            FB dueno 0 A
            FB gano 0 A
            FB masade 0 A
            FB masatr 0 A
        TAA
        FZ fijas j fija A
        FZ fv j LF da j JO 32 A
        FZ fm j LF dm j JO 32 A
        FZ fp j LF dp j JO 32 A
        S j P jefe C fija H> LF da jefe BJ LF dc jefe BJ LF dm jefe BJ LF dp jefe T
            FZ gano j LF gano j BJ 1 A
            FZ masade j LF masade j BJ LF da j BJ LF dc j JB LF da jefe JB LF dc jefe A
            FZ masatr j LF masatr j BJ LF dm j BJ LF dp j JB LF dm jefe JB LF dp jefe A
        Y
            FZ gano j 0 A
            FZ masade j 0 A
            FZ masatr j 0 A
        TAA
        Z j j BJ 1 A
    TAA
    # la corona: ganarle a la jefa en dos exámenes seguidos, y entre los dos no haber hecho menos ni hacia adelante ni hacia atrás
    Z primera 0 A
    Z j 1 A
    G j H<= sillas
        S LF gano j H>= 2 C LF masade j H>= 0 C LF masatr j H>= 0 T
            S primera H== 0 T Z primera j A Y S (LF masade j BJ LF masatr j) BO LF gano primera H> (LF masade primera BJ LF masatr primera) BO LF gano j T Z primera j A TAA TAA
        TAA
        Z j j BJ 1 A
    TAA
    S primera H> 0 NQ ronda H== 0 T
        Z q 1 A
        S primera H> 0 T
            Z jefe primera A
            Z cambios cambios BJ 1 A
            Z q LF gano jefe BO 32 A
        TAA
${escribe('jefe','        ')}        V "RECORD ronda", ronda, "| avanza", LF fv jefe, "| tocada atras", LF dc jefe JO 32, "| musculo", LF fm jefe, "| pared", LF fp jefe, "| las cuatro bien en", LF bien jefe, "de 32 | le gano a la anterior por: adelante", LF masade jefe JO q, "atras", LF masatr jefe JO q, "| de la camada", LF camada jefe, "| letras:", letras A
        Z j 1 A
        G j H<= sillas
            FZ gano j 0 A
            FZ masade j 0 A
            FZ masatr j 0 A
            Z j j BJ 1 A
        TAA
    TAA
    # entra a la mesa la cría que en este mismo examen le gana a la que más se le parece. La jefa no se toca
    Z j sillas BJ 1 A
    G j H<= FH van
        Z i LF van j A
        Z fija LF da j BJ LF dc j BJ LF dm j BJ LF dp j A
        Z sitio FH fijas BJ 1 A
        Z k 1 A
        G k H<= FH fijas
            S LF fijas k H== fija T Z sitio JB 1 A TAA
            Z k k BJ 1 A
        TAA
        S sitio H> caben T
            Z cerca kk BJ 1 A
            Z k 1 A
            G k H<= FH fijas
                Z v 0 A
                Z q 1 A
                G q H<= kk
                    S LF padres ((k JB 1) BO kk BJ q) P LF hijos ((i JB 1) BO kk BJ q) T Z v v BJ 1 A TAA
                    Z q q BJ 1 A
                TAA
                S v H< cerca C k P jefe T
                    Z cerca v A
                    Z sitio k A
                TAA
                Z k k BJ 1 A
            TAA
            S LF fijas sitio H>= fija T Z sitio 0 A TAA
        TAA
        S sitio H> 0 T
${genes.replace('S ronda H> 0 T\n                Z entran','S sitio H> 0 T\n                Z entran')}            S sitio H> FH fijas T
                FB fijas 0 A
                FB fv 0 A
                FB fm 0 A
                FB fp 0 A
                FB camada 0 A
                FB dueno 0 A
                FB gano 0 A
                FB masade 0 A
                FB masatr 0 A
            TAA
            FZ fijas sitio fija A
            FZ fv sitio LF da j JO 32 A
            FZ fm sitio LF dm j JO 32 A
            FZ fp sitio LF dp j JO 32 A
            FZ camada sitio ronda A
            FZ dueno sitio i A
            FZ gano sitio 0 A
            FZ masade sitio 0 A
            FZ masatr sitio 0 A
            S fija H> LF fijas jefe T
                FZ gano sitio 1 A
                FZ masade sitio LF da j BJ LF dc j JB LF da jefe JB LF dc jefe A
                FZ masatr sitio LF dm j BJ LF dp j JB LF dm jefe JB LF dp jefe A
            TAA
            FB "entraron.txt" ronda OB " " OB fija JO 32 OB " " OB LF dm j JO 32 OB " " OB LF dp j JO 32 OB " " OB LF da j JO 32 OB " " OB genes OB q OB v A
            FZ plazos sitio LF hlazos i A
            Z k 1 A
            G k H<= kk
                FZ padres ((sitio JB 1) BO kk BJ k) LF hijos ((i JB 1) BO kk BJ k) A
                Z k k BJ 1 A
            TAA
        TAA
        Z j j BJ 1 A
    TAA
`);
ed('        V "PARTE ronda", ronda, "| records", cambios,','        V "PARTE ronda", ronda, "| jefa: avanza", LF fv jefe, "tocada atras", LF dc jefe JO 32, "musculo", LF fm jefe, "pared", LF fp jefe, "bien en", LF bien jefe, "| records", cambios,');
fs.mkdirSync(D+'siembra1',{recursive:true});fs.writeFileSync(D+'siembra1/entero.adn',c);
