// luck is not enough: a rival is weighed start by start against the crowned one over every exam they share, and has to win by more than the noise
const fs=require('fs'),D=__dirname+'/';let c=fs.readFileSync(D+'siembra7/entero.adn','utf8');const ed=(a,b,t=1)=>{if(c.split(a).length!==t+1)throw Error((c.split(a).length-1)+': '+a);c=c.split(a).join(b)};const cut=(a,z,b)=>{const i=c.indexOf(a),j=c.indexOf(z,i);if(i<0||j<0||c.indexOf(a,i+1)>=0)throw Error('corte '+a);c=c.slice(0,i)+b+c.slice(j)};
ed('    FI comida INT A\n    FI nota INT A\n','    FI comida INT A\n    FI nota INT A\n    # lo que valió cada comienzo, para comparar de a uno\n    FI valor INT A\n');
ed('            Z comen comen BJ k A\n','            Z comen comen BJ k A\n            Z vale pa BJ pb A\n');
ed('                Z donde donde BJ 1 A\n                Z doble doble BJ pa BJ pb A\n            TAA\n','                Z donde donde BJ 1 A\n                Z doble doble BJ pa BJ pb A\n                Z vale vale BO 2 A\n            TAA\n            FB valor vale A\n');
ed('FI masnota INT A\n','FI masnota INT A\nFI baile INT A\n');for(const t of ['            ','                '])ed('\n'+t+'FB masnota 0 A\n','\n'+t+'FB masnota 0 A\n'+t+'FB baile 0 A\n');
const sq=(s,j)=>`${s}Z cual 1 A\n${s}G cual H<= 32\n${s}    Z dif LF valor ((${j} JB 1) BO 32 BJ cual) JB LF valor ((jefe JB 1) BO 32 BJ cual) A\n${s}    Z junta junta BJ dif BO dif A\n${s}    Z cual cual BJ 1 A\n${s}TAA\n`;
cut('        S j P jefe C fija H> LF nota jefe T\n','        Z j j BJ 1 A\n    TAA\n    # la corona',`        # se suman todos los exámenes que rindió junto a esta jefa, los buenos y los malos, y cuánto bailan de un comienzo a otro
        S j P jefe T
            FZ gano j LF gano j BJ 1 A
            FZ masade j LF masade j BJ LF ade j JB LF ade jefe A
            FZ masatr j LF masatr j BJ LF atr j JB LF atr jefe A
            FZ masbien j LF masbien j BJ LF bien j JB LF bien jefe A
            FZ masmansa j LF masmansa j BJ LF mansa j JB LF mansa jefe A
            FZ masnota j LF masnota j BJ LF nota j JB LF nota jefe A
            Z junta 0 A
${sq('            ','j')}            FZ baile j LF baile j BJ junta A
        TAA
`);
ed('            FZ masnota j 0 A\n','            FZ masnota j 0 A\n            FZ baile j 0 A\n');
ed('# la corona: ganarle a la jefa en dos exámenes seguidos,','# la corona: ganarle a la jefa, en dos exámenes o más, por tres veces lo que bailan los números (con 29 rivales, dos veces daría coronas de suerte),');
ed('C LF masmansa j H>= 0 T','C LF masmansa j H>= 0 C LF masnota j H> 0 C LF masnota j BO LF masnota j H> 9 BO LF baile j T');
ed('            S LF fijas sitio H>= fija T Z sitio 0 A TAA\n',`            # y tiene que ganarle por el doble de lo que bailan los números entre las dos
            Z gana fija JB LF fijas sitio A
            S gana H<= 0 T Z sitio 0 A Y
                Z junta 0 A
                Z cual 1 A
                G cual H<= 32
                    Z dif LF valor ((j JB 1) BO 32 BJ cual) JB LF valor ((sitio JB 1) BO 32 BJ cual) A
                    Z junta junta BJ dif BO dif A
                    Z cual cual BJ 1 A
                TAA
                S gana BO gana H< 4 BO junta T Z sitio 0 A TAA
            TAA
`);
cut('            S fija H> LF fijas jefe T\n','            FB "entraron.txt"',`            FZ gano sitio 1 A
            FZ masade sitio LF ade j JB LF ade jefe A
            FZ masatr sitio LF atr j JB LF atr jefe A
            FZ masbien sitio LF bien j JB LF bien jefe A
            FZ masmansa sitio LF mansa j JB LF mansa jefe A
            FZ masnota sitio LF nota j JB LF nota jefe A
            Z junta 0 A
${sq('            ','j')}            FZ baile sitio junta A
            Z cual 1 A
            G cual H<= 32
                FZ valor ((sitio JB 1) BO 32 BJ cual) LF valor ((j JB 1) BO 32 BJ cual) A
                Z cual cual BJ 1 A
            TAA
`);
ed('Z azar 86 A','Z azar 87 A');ed('comienzo 360000000 BJ','comienzo 370000000 BJ');
fs.mkdirSync(D+'siembra8',{recursive:true});fs.writeFileSync(D+'siembra8/entero.adn',c);console.log('ok');
