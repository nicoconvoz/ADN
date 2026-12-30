// the judge of the four: a swim with the four fine is worth double, and the crown does not go back in any of them
const fs=require('fs'),D=__dirname+'/';let c=fs.readFileSync(D+'siembra3/entero.adn','utf8');const ed=(a,b,n=1)=>{if(c.split(a).length!==n+1)throw Error((c.split(a).length-1)+': '+a);c=c.split(a).join(b)};
const four='LF nados (u BJ 1) H> 0 C LF nados (u BJ 3) H> LF nados (u BJ 2) C LF nados (u BJ 4) H> 0 C LF nados (u BJ 5) H> 0';
const twice='MI peor (LF nados (u BJ 1), LF nados (u BJ 3)) BJ MI peor (LF nados (u BJ 4), LF nados (u BJ 5))';
// first stage, two starts
ed('                Z sp 0 A\n                G q H< 2\n','                Z sp 0 A\n                Z doble 0 A\n                G q H< 2\n');
ed('                    Z sp sp BJ LF nados (u BJ 5) A\n                    Z q q BJ 1 A\n',`                    Z sp sp BJ LF nados (u BJ 5) A\n                    S ${four} T Z doble doble BJ ${twice} A TAA\n                    Z q q BJ 1 A\n`);
ed('FZ notas i MI peor (sv, sc) BJ MI peor (sm, sp) A','FZ notas i MI peor (sv, sc) BJ MI peor (sm, sp) BJ doble A');
// final exam
ed('    FI bien INT A\n','    FI bien INT A\n    # el juez de las cuatro bien: el nado que las tiene vale doble\n    FI nota INT A\n');
ed('        Z st 0 A\n        Z q 1 A\n        G q H<= 32\n','        Z st 0 A\n        Z doble 0 A\n        Z q 1 A\n        G q H<= 32\n');
ed('T Z st st BJ 1 A TAA',`T\n                Z st st BJ 1 A\n                Z doble doble BJ ${twice} A\n            TAA`);
ed('        FB atr MI peor (sm, sp) A\n','        FB atr MI peor (sm, sp) A\n        FB nota MI peor (sv, sc) BJ MI peor (sm, sp) BJ doble A\n');
ed('LF ade j BJ LF atr j H> LF ade jefe BJ LF atr jefe','LF nota j H> LF nota jefe');
ed('Z fija LF ade j BJ LF atr j A','Z fija LF nota j A',2);
ed('fija H> LF ade jefe BJ LF atr jefe','fija H> LF nota jefe');
ed('    FI bien INT A\n','    FI bien INT A\n');ed('FI masatr INT A\n','FI masatr INT A\nFI masbien INT A\nFI masnota INT A\n');for(const t of ['            ','                '])ed('\n'+t+'FB masatr 0 A\n','\n'+t+'FB masatr 0 A\n'+t+'FB masbien 0 A\n'+t+'FB masnota 0 A\n');
ed('            FZ masatr sitio 0 A\n','            FZ masatr sitio 0 A\n            FZ masbien sitio 0 A\n            FZ masnota sitio 0 A\n');
ed('FZ masatr sitio LF atr j JB LF atr jefe A\n','FZ masatr sitio LF atr j JB LF atr jefe A\n                FZ masbien sitio LF bien j JB LF bien jefe A\n                FZ masnota sitio LF nota j JB LF nota jefe A\n');
ed('BJ LF atr j JB LF atr jefe A\n','BJ LF atr j JB LF atr jefe A\n            FZ masbien j LF masbien j BJ LF bien j JB LF bien jefe A\n            FZ masnota j LF masnota j BJ LF nota j JB LF nota jefe A\n');
ed('            FZ masatr j 0 A\n','            FZ masatr j 0 A\n            FZ masbien j 0 A\n            FZ masnota j 0 A\n',2);
ed('C LF masatr j H>= 0 T','C LF masatr j H>= 0 C LF masbien j H>= 0 T');
ed('(LF masade j BJ LF masatr j) BO LF gano primera H> (LF masade primera BJ LF masatr primera) BO LF gano j','LF masnota j BO LF gano primera H> LF masnota primera BO LF gano j');
ed('no haber hecho menos ni hacia adelante ni hacia atrás','no haber hecho menos ni hacia adelante, ni hacia atrás, ni en las cuatro bien');
ed('Z azar 82 A','Z azar 83 A');ed('comienzo 320000000 BJ','comienzo 330000000 BJ');
fs.mkdirSync(D+'siembra4',{recursive:true});fs.writeFileSync(D+'siembra4/entero.adn',c);console.log('ok');
