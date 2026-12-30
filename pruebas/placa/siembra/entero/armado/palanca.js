// the lever, with the pause only when the gear changes and as a gene of each worm: it travels in hundreds with how many relatives it hears
const fs=require('fs'),D=__dirname+'/';let c=require('./marcha.js')(fs.readFileSync(D+'siembra2/entero.adn','utf8'));const ed=(a,b,n=1)=>{if(c.split(a).length!==n+1)throw Error((c.split(a).length-1)+': '+a);c=c.split(a).join(b)};
ed('S tocado C pasos H< toque BJ quieta C','S marcha H< 0 C pasos H< toque BJ quieta C');
ed('mlado, LF hlazos i, comienzo','mlado, LF hlazos i OJ 100, comienzo',2);ed('250 BJ (comienzo BO 97) OJ 150)','250 BJ (comienzo BO 97) OJ 150, LF hlazos i JO 100)',2);
ed('        FB hlazos LF plazos (p1 BJ 1) A\n',`        # cuánto se queda quieta la cola al pasar a la reversa, en cincuentavos de segundo: una de cada cuatro crías la cambia, de a poco o mucho
        Z espera LF plazos (p1 BJ 1) A
        S i H> sillas T
            Z azar MI suerte (azar) A
            Z k azar JO 65536 OJ 32 A
            S k H< 7 T
                Z v 1 A
                G k H> 0
                    Z v v BO 2 A
                    Z k k JB 1 A
                TAA
                Z azar MI suerte (azar) A
                S azar JO 65536 OJ 2 H== 0 T Z v JB v A TAA
                Z v espera JO 100 BJ v A
                S v H< 0 T Z v 0 A TAA
                S v H> 125 T Z v 125 A TAA
                Z espera v BO 100 BJ espera OJ 100 A
            TAA
        TAA
        FB hlazos espera A
`);
ed('            FZ plazos sitio LF hlazos i A','            FZ plazos sitio LF hlazos i A');
ed('"bien en", LF bien jefe, "| records"','"bien en", LF bien jefe, "quieta", LF plazos jefe JO 100, "| records"');ed('"| de la camada", LF camada jefe,','"| de la camada", LF camada jefe, "| quieta", LF plazos jefe JO 100,');
ed('Z azar 81 A','Z azar 82 A');ed('comienzo 310000000 BJ','comienzo 320000000 BJ');
fs.mkdirSync(D+'siembra3',{recursive:true});fs.writeFileSync(D+'siembra3/entero.adn',c);
