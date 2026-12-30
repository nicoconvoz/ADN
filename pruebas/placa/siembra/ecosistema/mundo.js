// the world inside the swim: how much each liquid holds sideways, how long the body takes to bend in it, thick bands and currents.
// Calm water is (14, 100, 0, 0) and has to give the same swim as always
module.exports=function(c){const i=c.indexOf('M nado\n'),j=c.indexOf('# de dos cosas, la que hizo menos');let n=c.slice(i,j);const ed=(a,b,t=1)=>{if(n.split(a).length!==t+1)throw Error((n.split(a).length-1)+': '+a);n=n.split(a).join(b)};
ed('toque INT, quieta INT A\n','toque INT, quieta INT, costado INT, espesor INT, grumo INT, corriente INT A\n');
ed('Z marcha 1 A\nG pasos H< final\n',`Z marcha 1 A
# el mundo (ideas de Nicolás): cuánto frena el líquido de costado por cada 10 de punta, y cuánto tarda el cuerpo en doblarse en él. Las franjas
# espesas y las corrientes van y vienen cada largo de gusano, y cada comienzo las tiene para otro lado
Z giro costado BO 144675925 A
Z filo costado JB 10 A
Z medio espesor BO 15 A
Z sesgo (comienzo BO 104729) OJ 6283 BO 1000 A
Z fase (comienzo BO 7919) OJ 6283 BO 1000 A
Z sesgoc MI onda (sesgo BJ 1570796) A
Z sesgos MI onda (sesgo) A
FI barro (24) Z 100 A
FI lleva (24) Z 0 A
G pasos H< final
    S grumo BJ corriente H> 0 T
        Z ca MI onda (rumbo JO 1000 BJ 1570796) A
        Z sa MI onda (rumbo JO 1000) A
        Z k 1 A
        G k H<= 24
            Z tx lejosx JO 1000 BJ (ca BO LF cenx k JB sa BO LF ceny k) JO 1000000 A
            Z ty lejosy JO 1000 BJ (sa BO LF cenx k BJ ca BO LF ceny k) JO 1000000 A
            Z q (tx BO sesgoc BJ ty BO sesgos) JO 1000000 BO 6283 JO 1000 A
            FZ barro k 100 BJ grumo BO (1000000 BJ MI onda (q BJ fase)) JO 2000000 A
            FZ lleva k corriente BO MI onda (q BJ fase BO 2) JO 50000000 A
            Z k k BJ 1 A
        TAA
    TAA
`);
ed('BO 2 JO 15 A\n        S u H> 350000','BO 20000 JO (medio BO (LF barro k BJ LF barro (k BJ 1)) JO 2) A\n        S u H> 350000');
ed('    Z k 1 A\n    G k H<= 24\n        FZ cenx k LF cenx k JB ma JO 24 A\n',`    # hacia dónde lleva la corriente, visto desde el gusano
    Z q MI onda (sesgo JB rumbo JO 1000) A
    Z u MI onda (sesgo JB rumbo JO 1000 BJ 1570796) A
    Z k 1 A
    G k H<= 24
        FZ cenx k LF cenx k JB ma JO 24 A
`);
ed('Z fxx 14000000 JB 4 BO ca BO ca JO 1000000 A','Z hondo LF barro k A\n        Z fxx (costado BO 1000000 JB filo BO ca BO ca JO 1000000) BO hondo JO 100 A');
ed('Z fxy JB (4 BO ca BO sa JO 1000000) A','Z fxy JB ((filo BO ca BO sa JO 1000000) BO hondo JO 100) A');
ed('Z fyy 14000000 JB 4 BO sa BO sa JO 1000000 A','Z fyy (costado BO 1000000 JB filo BO sa BO sa JO 1000000) BO hondo JO 100 A');
ed('Z ua pa JB LF erax k A','Z ua pa JB LF erax k BJ LF lleva k BO q JO 1000000 A');ed('Z ub pb JB LF eray k A','Z ub pb JB LF eray k JB LF lleva k BO u JO 1000000 A');
ed('JB tx BO pb BJ 2025462950000000 A','JB tx BO pb BJ giro BO 10000 BO hondo A');ed('BJ 2025462950 BO (LF ang k','BJ giro BO hondo JO 100 BO (LF ang k');
return c.slice(0,i)+n+c.slice(j)};
