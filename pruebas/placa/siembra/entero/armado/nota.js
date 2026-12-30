// each pair is worth its worst half: free with tail touched, water with wall
const fs=require('fs'),D=__dirname+'/';let c=fs.readFileSync(D+'siembra1/entero.adn','utf8');const ed=(a,b,n=1)=>{if(c.split(a).length!==n+1)throw Error((c.split(a).length-1)+': '+a);c=c.split(a).join(b)};
ed('Z azar 80 A','Z azar '+process.argv[2]+' A');ed('comienzo 300000000 BJ','comienzo '+process.argv[3]+' BJ');
ed('M principal\n',`# de dos cosas, la que hizo menos
M peor
L x INT, y INT A
S x H< y T TAG x A TAA
TAG y A

M principal
`);
ed('            G i H<= total\n                Z q 0 A\n                G q H< 2\n','            G i H<= total\n                Z q 0 A\n                Z sv 0 A\n                Z sc 0 A\n                Z sm 0 A\n                Z sp 0 A\n                G q H< 2\n');
ed('                    FZ notas i LF notas i BJ LF nados (u BJ 1) BJ LF nados (u BJ 3) BJ LF nados (u BJ 4) BJ LF nados (u BJ 5) A\n                    Z q q BJ 1 A\n                TAA\n',`                    Z sv sv BJ LF nados (u BJ 1) A
                    Z sc sc BJ LF nados (u BJ 3) A
                    Z sm sm BJ LF nados (u BJ 4) A
                    Z sp sp BJ LF nados (u BJ 5) A
                    Z q q BJ 1 A
                TAA
                FZ notas i MI peor (sv, sc) BJ MI peor (sm, sp) A
`);
ed('    # la nota suma lo que hace bien en las cuatro: adelante si está suelto o le tocan la cola, atrás si le tocan la nariz\n','    # la nota suma dos pares, y cada par vale lo que su peor mitad: adelante, suelto o si le tocan la cola; atrás, si le tocan la nariz en el agua\n    # o contra la pared. Así el que rebota en la pared sin saber nadar no gana nada\n    FI ade INT A\n    FI atr INT A\n');
ed('        FB bien st A\n','        FB bien st A\n        FB ade MI peor (sv, sc) A\n        FB atr MI peor (sm, sp) A\n');
for(const j of['j','jefe'])c=c.split(`LF da ${j} BJ LF dc ${j} BJ LF dm ${j} BJ LF dp ${j}`).join(`LF ade ${j} BJ LF atr ${j}`);
c=c.split('BJ LF da j BJ LF dc j JB LF da jefe JB LF dc jefe').join('BJ LF ade j JB LF ade jefe').split('BJ LF dm j BJ LF dp j JB LF dm jefe JB LF dp jefe').join('BJ LF atr j JB LF atr jefe');
ed('masade sitio LF da j BJ LF dc j JB LF da jefe JB LF dc jefe','masade sitio LF ade j JB LF ade jefe');ed('masatr sitio LF dm j BJ LF dp j JB LF dm jefe JB LF dp jefe','masatr sitio LF atr j JB LF atr jefe');
if(/LF d[acmp] j(efe)? (BJ|JB)/.test(c))throw Error('queda '+c.match(/.*LF d[acmp] j(efe)? (BJ|JB).*/)[0]);
fs.mkdirSync(D+process.argv[4],{recursive:true});fs.writeFileSync(D+process.argv[4]+'/entero.adn',c);
