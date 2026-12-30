// the same muscles from head to tail. wires: they keep their own; senses: neurons feel where their muscles went; ese: the front half pulls the other way
module.exports=(c,{cable,siente,ese})=>{const put=(a,t,after)=>{if(c.split(a).length!==2)throw Error(a);c=c.replace(a,()=>after?a+t:t+a)};
const rank=(lado,fin)=>`Z ia 1 A
G ia H<= FH musc
    Z i LF musc ia A
    Z q 0 A
    Z u 0 A
    Z ja 1 A
    G ja H<= FH musc
        Z j LF musc ja A
        S (LF z i H> 0) H== (LF z j H> 0) T
            Z u u BJ 1 A
            S LF x j H< LF x i NQ (LF x j H== LF x i C ja H<= ia) T Z q q BJ 1 A TAA
        TAA
        Z ja ja BJ 1 A
    TAA
    ${fin}
    Z ia ia BJ 1 A
TAA
`;
if(!cable)put('FI moye INT A\nFI mcodo INT A\n','FI corre INT A\n'+rank('','FB corre largo BO (2 BO q JB 1 JB u) JO u A')+`Z ia 1 A
G ia H<= FH musc
    FZ x (LF musc ia) LF corre ia A
    Z ia ia BJ 1 A
TAA
`);
let t='';if(cable)t+=rank('','FZ mcodo ia ((2 BO q JB 1) BO 23 JO (2 BO u) BJ 1) A');
if(siente)t+=`Z ia 1 A
G ia H<= FH neu
    Z q 0 A
    Z ja 1 A
    G ja H<= FH musc
        S LF x (LF musc ja) H< LF x (LF neu ia) T Z q q BJ 1 A TAA
        Z ja ja BJ 1 A
    TAA
    Z k q BO 23 JO FH musc BJ 1 A
    S k H> 23 T Z k 23 A TAA
    FZ codo ia k A
    Z ia ia BJ 1 A
TAA
`;
if(ese)t+=`Z ia 1 A
G ia H<= FH musc
    S LF mcodo ia H< 12 T FZ mlado ia JB LF mlado ia A TAA
    Z ia ia BJ 1 A
TAA
`;
if(t)put('    FB mlado k A\n    Z ia ia BJ 1 A\nTAA\n',t,true);return c};
